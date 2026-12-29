// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

auto LAUNCHER::GET::turned(
  Whole first, Whole seat, Whole cursor, Whole rows, Whole window) -> Whole {
  if (cursor < seat) return first - std::min(first, seat - cursor);
  const Whole last = rows > window ? rows - window : 0;
  return std::min(first + cursor - seat, last);
}
