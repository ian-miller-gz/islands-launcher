// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
Vector<WINDOW::Area> stated;
Flag shaped = false;

auto equal(const WINDOW::Area &one, const WINDOW::Area &other) -> Flag {
  return one.x == other.x && one.y == other.y && one.w == other.w &&
         one.h == other.h;
}

auto pixels(Float side) -> Whole {
  return static_cast<Whole>(std::max(std::round(side), 0.0f));
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::rim(Float unit) -> Float {
  return std::max(std::round(unit), 1.0f) / unit;
}

auto LAUNCHER::BEAMS::plates(const Place &place) -> Vector<PAGES::Place> {
  Vector<PAGES::Place> found;
  for (const PAGES::Place &plate : {place.plate, place.cancel, place.hide})
    if (plate.w > 0) found.push_back(plate);
  return found;
}

auto LAUNCHER::BEAMS::areas(const Place &place, Float unit)
  -> Vector<WINDOW::Area> {
  Vector<PAGES::Place> all;
  for (const Beam &beam : place.beams)
    all.push_back({.x = beam.x, .y = beam.y, .w = beam.w, .h = beam.h});
  for (const PAGES::Place &plate : plates(place)) all.push_back(plate);
  Vector<WINDOW::Area> found;
  const Float round = rim(unit);
  for (const PAGES::Place &each : all)
    found.push_back(
      {.x = pixels((each.x - round) * unit),
       .y = pixels((each.y - round) * unit),
       .w = pixels((each.w + round * 2) * unit),
       .h = pixels((each.h + round * 2) * unit)});
  return found;
}

void LAUNCHER::BEAMS::shape(const Vector<WINDOW::Area> &areas) {
  if (std::ranges::equal(areas, stated, equal)) return;
  stated = areas;
  shaped = WINDOW::outline(areas) && !areas.empty();
}

auto LAUNCHER::BEAMS::GET::cut() -> Flag { return shaped; }
