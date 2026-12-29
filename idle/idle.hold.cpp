// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/window/backend.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::IDLE {
namespace {
struct Extremes {
  Float lightest, darkest;
};

constexpr Extremes LIGHT = {269, 301}, DARK = {301, 364};

Moment kept = Moment::RUNNING;
Float given = 0;
Float shown = MOMENT;
Float last = 0;

auto drift() -> Float {
  const Float now = CLOCK::GET::elapsed();
  const Flag moves = WINDOW::GET::focused() && !SETTINGS::GET::still();
  if (kept == Moment::RUNNING && moves) shown += now - last;
  last = now;
  return shown;
}
}  // namespace
}  // namespace LAUNCHER::IDLE

void LAUNCHER::IDLE::hold(Moment moment, Float seconds) {
  kept = moment;
  given = seconds;
}

auto LAUNCHER::IDLE::GET::moment() -> Float {
  const Float running = drift();
  const Extremes &found = GUI::GET::theme() == GUI::DARK ? DARK : LIGHT;
  const Float moments[] = {running, found.lightest, found.darkest, given};
  return moments[static_cast<Whole>(kept)];
}
