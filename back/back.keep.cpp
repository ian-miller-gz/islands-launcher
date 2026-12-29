// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../cartridge.hpp"
#include "back.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::BACK {
namespace {
Flag swept = false;
}  // namespace
}  // namespace LAUNCHER::BACK

void LAUNCHER::BACK::poll() {
  if (refusal.directory != chosen) refusal = {};
  if (KEPT::GET::on(KEEPS) || STORE::GET::running()) {
    swept = false;
    return;
  }
  if (swept) return;
  swept = true;
  lapse();
  UNINSTALL::discard(fs::path(STORE::GET::stage()) / STORE::BEFORE);
}
