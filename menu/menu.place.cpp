// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::MENU {
namespace {
constexpr Float APART = 2, RIM = 8;

struct Line {
  Float at, held, plate, window;
};

auto inside(const Line &line, Float from) -> Float {
  return std::max(RIM, std::min(from, line.window - RIM - line.plate));
}

auto over(const Line &line, Float from) -> Flag {
  return from + line.plate + RIM > line.window;
}
}  // namespace
}  // namespace LAUNCHER::MENU

auto LAUNCHER::MENU::GET::place(
  GUI::Position at, GUI::Extent held, GUI::Extent plate, GUI::Extent window)
  -> GUI::Position {
  const Line across = {at.x, held.w, plate.w, window.w};
  const Line down = {at.y, held.h, plate.h, window.h};
  const Float east = at.x + APART, under = at.y + held.h + APART;
  const Float west = at.x + held.w - APART - plate.w;
  const Float above = at.y - APART - plate.h;
  return {
    .x = inside(across, over(across, east) ? west : east),
    .y = inside(down, over(down, under) ? above : under)};
}
