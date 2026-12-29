// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::STRIP {
namespace {
constexpr Float WIDE = 132, SPACE = 8, UNDER = 2;

void seat(STRING::Hot bank, Whole at, Float east, Float width, Float high) {
  const String id = cell(bank, at);
  auto extent = GUI::GET::extent(document, id.c_str());
  extent.w = width;
  GUI::set(document, id.c_str(), extent);
  GUI::set(
    document, id.c_str(),
    GUI::Position{.x = -east, .y = high - extent.h - UNDER});
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::STRIP

auto LAUNCHER::LIBRARY::STRIP::reach() -> Float {
  const String id = cell(IDS::RUNCLEAR, 0);
  return GUI::GET::extent(document, id.c_str()).w + (SPACE + WIDE) * 2;
}

void LAUNCHER::LIBRARY::STRIP::lay(Whole at, Float high) {
  const Float room = GUI::GET::measured(document, cell(IDS::RUN, at).c_str()).w;
  const Float last =
    GUI::GET::extent(document, cell(IDS::RUNCLEAR, at).c_str()).w;
  const Float each = std::clamp((room - last) / 2 - SPACE, 0.0f, WIDE);
  seat(IDS::RUNCLEAR, at, 0, last, high);
  seat(IDS::RUNSECOND, at, last + SPACE, each, high);
  seat(IDS::RUNFIRST, at, last + SPACE + each + SPACE, each, high);
}
