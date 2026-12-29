// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot NEWEST =
  "ian-miller-gz/islands-installer/releases/latest/download/";
constexpr STRING::Hot PART = ".part";
constexpr STRING::Hot SIGNED = "INSTALLER_VERSION=";
constexpr STRING::Hot MARKED = "$InstallerVersion";
constexpr Whole REFUSAL = 1;
constexpr STRING::Hot ANSWERED = "settings.answered";
constexpr STRING::Hot FOREIGN = "settings.foreign";
constexpr STRING::Hot UNWRITTEN = "settings.unwritten";

std::shared_ptr<WIRE::Transfer> current;

auto address() -> String {
  return STORE::GET::served(
    String(STORE::FORGE) + NEWEST + fs::path(SEATED).filename().string());
}

auto recognized(const String &body) -> Flag {
  return body.find(SIGNED) != String::npos || body.find(MARKED) != String::npos;
}

auto seated(const String &body) -> Flag {
  const fs::path into = SEATED;
  const fs::path part = into.string() + PART;
  std::error_code slip;
  fs::create_directories(into.parent_path(), slip);
  {
    IO::STREAMS::Output out(part.string(), std::ios::binary);
    out << body;
    if (!out.flush()) return false;
  }
  fs::rename(part, into, slip);
  return !slip;
}

void taken(WIRE::Transfer &transfer) {
  NETWORK::WEB::Result &answer = transfer.answer;
  if (!WIRE::GET::served(answer)) return;
  if (!recognized(answer.body))
    answer = {.ok = false, .error = FOREIGN};
  else if (!seated(answer.body))
    answer = {.ok = false, .error = UNWRITTEN};
}

auto fault(const NETWORK::WEB::Result &answer) -> STRING::Hot {
  if (answer.error == UNWRITTEN) return STORE::FAULT::DISK;
  if (answer.ok || answer.error == FOREIGN) return STORE::FAULT::ISLANDS;
  return STORE::FAULT::NETWORK;
}

auto slip(const NETWORK::WEB::Result &answer) -> STORE::State {
  if (answer.error.empty()) return {ANSWERED, {std::to_string(answer.status)}};
  if (answer.error == UNWRITTEN) return {UNWRITTEN, {SEATED}};
  return {answer.error};
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::INSTALLER::wait(Offer &offer) -> Whole {
  if (!current) {
    current = std::make_shared<WIRE::Transfer>();
    current->url = address();
    current->taken = taken;
    WIRE::send(current, true);
  }
  if (!current->done.load(std::memory_order_acquire))
    return ISLANDS::SELECT::NONE;
  const NETWORK::WEB::Result answer = std::exchange(current, nullptr)->answer;
  if (WIRE::GET::served(answer)) return 0;
  offer.fault = fault(answer);
  STORE::note(STORE::GET::told(slip(answer)));
  return REFUSAL;
}

void LAUNCHER::LINE::INSTALLER::quit() {
  if (current) current->watch.stopped = true;
  current.reset();
}
