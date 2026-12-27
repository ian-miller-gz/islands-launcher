// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE::STAGE {
namespace {
constexpr STRING::Hot KEPT = "kept ";
constexpr STRING::Hot BUILD = "build ";
constexpr STRING::Hot UNDERWAY = ".git/islands.compiling";
constexpr STRING::Hot WAITING = ".git/islands.compiled";
constexpr Char SPACE = ' ';
}  // namespace
}  // namespace LAUNCHER::STORE::STAGE

auto LAUNCHER::STORE::STAGE::kept(const Offer &offer) -> String {
  return String(SCRIPT) + KEPT + SHELL::OS::quote(GET::staging(offer)) + SPACE +
         SHELL::OS::quote(GET::origin(offer)) + SPACE +
         SHELL::OS::quote(String(REF) + GET::branch(offer));
}

auto LAUNCHER::STORE::STAGE::build(const Offer &offer) -> String {
  return String(SCRIPT) + BUILD + SHELL::OS::quote(GET::staging(offer));
}

auto LAUNCHER::STORE::STAGE::marked(const Offer &offer) -> Flag {
  const fs::path home = GET::staging(offer);
  std::error_code slip;
  return fs::exists(home / UNDERWAY, slip) || fs::exists(home / WAITING, slip);
}

void LAUNCHER::STORE::STAGE::keep(const Offer &offer) {
  const fs::path home = GET::staging(offer);
  std::error_code slip;
  fs::rename(home / UNDERWAY, home / WAITING, slip);
}
