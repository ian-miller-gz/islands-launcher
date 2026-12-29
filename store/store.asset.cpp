// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <logger.hpp>
#include <utility>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE::ASSET {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr STRING::Hot NAMELESS = "the manifest names no release";
constexpr STRING::Hot UNSEATED = "cannot be moved: ";
constexpr Whole REFUSAL = 1;

std::shared_ptr<WIRE::Transfer> current;
Whole begun = 0;

void unpacked(WIRE::Transfer &transfer) {
  if (!WIRE::GET::served(transfer.answer)) return;
  transfer.answer.ok =
    ARCHIVE::unpack(transfer.answer.body, transfer.into, transfer.answer.error);
  std::error_code slip;
  if (!transfer.answer.ok || transfer.watch.stopped)
    fs::remove_all(transfer.into, slip);
}

auto begin(const Offer &offer) -> std::shared_ptr<WIRE::Transfer> {
  auto transfer = std::make_shared<WIRE::Transfer>();
  begun += 1;
  transfer->url = GET::served(address(offer));
  transfer->taken = unpacked;
  transfer->into = GET::staging(offer) + PART + std::to_string(begun);
  LOGGER::get(CATEGORY).info(
    "%s: fetching %s", offer.leaf.c_str(), transfer->url.c_str());
  WIRE::send(transfer, true);
  return transfer;
}

auto refused(Offer &offer, STRING::Hot fault, const String &line) -> Whole {
  offer.fault = fault;
  note(line);
  return REFUSAL;
}

auto seated(Offer &offer, const String &part) -> Whole {
  const fs::path whole = GET::staging(offer);
  std::error_code slip;
  fs::remove_all(whole, slip);
  fs::rename(part, whole, slip);
  if (slip) return refused(offer, FAULT::DISK, UNSEATED + slip.message());
  offer.packed = true;
  return 0;
}

auto closed(Offer &offer, const WIRE::Transfer &transfer) -> Whole {
  const NETWORK::WEB::Result &answer = transfer.answer;
  if (WIRE::GET::served(answer)) return seated(offer, transfer.into);
  if (answer.status != STORE::ABSENT || !compiles())
    return refused(offer, GET::fault(answer), GET::reason(answer));
  LOGGER::get(CATEGORY).info(
    "%s: no package of %s, so it is compiled here", offer.leaf.c_str(),
    offer.release.c_str());
  return 0;
}
}  // namespace
}  // namespace LAUNCHER::STORE::ASSET

auto LAUNCHER::STORE::ASSET::wait(Offer &offer) -> Whole {
  if (!current) {
    offer.packed = false;
    if (compiled(offer)) return 0;
    if (offer.release.empty()) return refused(offer, FAULT::ABSENT, NAMELESS);
    current = begin(offer);
  }
  if (!current->done.load(std::memory_order_acquire))
    return ISLANDS::SELECT::NONE;
  return closed(offer, *std::exchange(current, nullptr));
}

void LAUNCHER::STORE::ASSET::rest() {
  if (current) current->watch.stopped = true;
  current.reset();
}

auto LAUNCHER::STORE::ASSET::amount() -> Amount {
  if (!current) return {};
  return {
    .received = current->watch.received, .expected = current->watch.expected};
}
