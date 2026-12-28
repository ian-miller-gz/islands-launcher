// SPDX-License-Identifier: AGPL-3.0-or-later
#include <atomic>
#include <filesystem>
#include <logger.hpp>
#include <memory>
#include <thread>

#include <common/platform/selection.hpp>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE::ASSET {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr Whole REFUSAL = 1;
#if SR_PLATFORM == SR_WINDOWS
constexpr STRING::Hot TAIL = "-windows-x64.zip";
constexpr Flag PACKED = true, COMPILES = false;
#elif defined(__linux__) && defined(__x86_64__)
constexpr STRING::Hot TAIL = "-linux-x64.zip";
constexpr Flag PACKED = true, COMPILES = true;
#else
constexpr STRING::Hot TAIL = "";
constexpr Flag PACKED = false, COMPILES = true;
#endif

auto sourced(const Offer &offer) -> Flag {
  if (!COMPILES) return false;
  return !PACKED || offer.release.empty() ||
         LAUNCHER::STORE::GET::reached(offer);
}

struct Transfer {
  String url;
  String into;
  String error;
  Flag absent = false;
  std::atomic<Flag> done = false;
};

std::shared_ptr<Transfer> current;

void carry(std::shared_ptr<Transfer> transfer) {
  const NETWORK::WEB::Result answer = NETWORK::WEB::get(transfer->url);
  transfer->absent = answer.status == LAUNCHER::STORE::ABSENT;
  if (!answer.ok || answer.status != LAUNCHER::STORE::SERVED) {
    transfer->error = answer.error.empty()
                        ? "HTTP " + std::to_string(answer.status)
                        : answer.error;
  } else {
    std::error_code slip;
    fs::remove_all(transfer->into, slip);
    fs::create_directories(transfer->into, slip);
    LAUNCHER::STORE::ARCHIVE::unpack(
      answer.body, transfer->into, transfer->error);
  }
  transfer->done.store(true, std::memory_order_release);
}
}  // namespace
}  // namespace LAUNCHER::STORE::ASSET

auto LAUNCHER::STORE::ASSET::address(const Offer &offer) -> String {
  return GET::root(offer.repository) + RELEASES + offer.release + "/" +
         offer.leaf + "-" + offer.release + TAIL;
}

auto LAUNCHER::STORE::ASSET::wait(Offer &offer) -> Whole {
  LOGGER::Category &logger = LOGGER::get(CATEGORY);
  if (!current) {
    offer.packed = false;
    if (sourced(offer)) return 0;
    if (offer.release.empty()) {
      logger.error("%s: the manifest names no release", offer.leaf.c_str());
      return REFUSAL;
    }
    current = std::make_shared<Transfer>();
    current->url = address(offer);
    current->into = GET::staging(offer);
    logger.info("%s: fetching %s", offer.leaf.c_str(), current->url.c_str());
    std::thread(carry, current).detach();
    return ISLANDS::SELECT::NONE;
  }
  if (!current->done.load(std::memory_order_acquire))
    return ISLANDS::SELECT::NONE;
  const String error = current->error;
  const Flag absent = current->absent;
  current.reset();
  if (error.empty()) {
    logger.debug("%s: fetched and unpacked", offer.leaf.c_str());
    offer.packed = true;
    return 0;
  }
  if (absent && COMPILES) {
    logger.info(
      "%s: no package of %s, so it is compiled here", offer.leaf.c_str(),
      offer.release.c_str());
    return 0;
  }
  logger.error("%s: %s", offer.leaf.c_str(), error.c_str());
  return REFUSAL;
}

void LAUNCHER::STORE::ASSET::rest() { current.reset(); }
