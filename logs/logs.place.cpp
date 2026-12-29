// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr Float WEST = 16, TOP = 12, APART = 8, PITCH = 38;
constexpr Float BROADEST = 256, NARROWEST = 64, STEP = 8;
constexpr Whole LINES = 3;

auto laid(const Vector<Float> &wanted, Float room, Float most) -> Vector<Seat> {
  Vector<Seat> seats;
  Seat next = {.x = WEST, .y = TOP};
  for (const Float each : wanted) {
    next.w = std::min(each, most);
    if (next.x > WEST && next.x + next.w > room - WEST) {
      next.x = WEST;
      next.y += PITCH;
    }
    seats.push_back(next);
    next.x += next.w + APART;
  }
  return seats;
}
}  // namespace
}  // namespace LAUNCHER::LOGS

auto LAUNCHER::LOGS::GET::places(const Vector<Float> &wanted, Float room)
  -> Vector<Seat> {
  constexpr Float FOOT = TOP + PITCH * LINES;
  Float most = BROADEST;
  Vector<Seat> seats = laid(wanted, room, most);
  while (!seats.empty() && seats.back().y >= FOOT && most > NARROWEST) {
    most -= STEP;
    seats = laid(wanted, room, most);
  }
  return seats;
}
