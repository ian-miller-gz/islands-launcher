// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr Float DROP = 24, BETWEEN = 12;
constexpr Float FIELD = 0.86f, LARGEST = 120;
constexpr Float WEST = 24, AIR = 20, EAST = 28;
constexpr Float BIG = 27, SMALL = 16, GAP = 6;
constexpr Float TALL = 56, LETTERS = 360;
constexpr GUI::Extent PLATE = {440, 72}, CANCEL = {160, 36}, HIDE = {120, 36};

auto field(Float high) -> Float { return std::min(high * FIELD, LARGEST); }

void write(Place &found, const PAGES::Place &on, Float west) {
  const Float top = on.y + (on.h - BIG - GAP - SMALL) / 2;
  found.name = {.x = on.x + west, .y = top};
  found.step = {.x = on.x + west, .y = top + BIG + GAP};
  found.share = {.x = on.x + on.w - EAST, .y = on.y + (on.h - BIG) / 2};
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::foot(Flag beneath) -> Float {
  return DROP + HIDE.h + (beneath ? DROP + PLATE.h : 0);
}

auto LAUNCHER::BEAMS::carries(const PAGES::Place &beam, Float scale) -> Flag {
  const Float high = beam.h * scale;
  const Float room = beam.w * scale - WEST - field(high) - AIR - EAST;
  return high >= TALL && room >= LETTERS;
}

auto LAUNCHER::BEAMS::snapped(const PAGES::Place &place, Float unit)
  -> PAGES::Place {
  const auto near = [unit](Float at) { return std::round(at * unit) / unit; };
  const Float west = near(place.x), north = near(place.y);
  return {
    .x = west,
    .y = north,
    .w = near(place.x + place.w) - west,
    .h = near(place.y + place.h) - north};
}

void LAUNCHER::BEAMS::seat(
  Place &found, const Beam &carrier, const Moment &moment, const Ground &on) {
  const Beam &last = found.beams.back();
  const auto plated = [&](Float x, Float y, GUI::Extent size) {
    return snapped({.x = x, .y = y, .w = size.w, .h = size.h}, on.unit);
  };
  found.mark = field(carrier.h);
  Float top = last.y + last.h + DROP;
  if (found.beneath) {
    found.plate = plated(on.middle - PLATE.w / 2, top, PLATE);
    top += PLATE.h + DROP;
    write(found, found.plate, WEST);
  } else {
    write(
      found, {.x = carrier.x, .y = carrier.y, .w = carrier.w, .h = carrier.h},
      WEST + found.mark + AIR);
  }
  const Float west = on.middle - (CANCEL.w + BETWEEN + HIDE.w) / 2;
  if (!moment.late) found.cancel = plated(west, top, CANCEL);
  found.hide = plated(west + CANCEL.w + BETWEEN, top, HIDE);
}
