// SPDX-License-Identifier: AGPL-3.0-or-later
#include <array>
#include <cmath>
#include <island/graphics/text/text.hpp>
#include <island/graphics/windows.hpp>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr Float FIELD = 24;

Stand stood;

void lay(const PAGES::Place &place, Float round, GFX::Color color) {
  const Float west = place.x - round, north = place.y - round;
  const Float east = place.x + place.w + round;
  const Float south = place.y + place.h + round;
  const std::array<INK::Point, 4> corners = {
    {{west, north}, {east, north}, {east, south}, {west, south}}};
  INK::plate(corners, color);
}

void lay(const PAGES::Place &place, Float filled) {
  const MARK::Inks &inks = MARK::GET::inks();
  lay(place, rim(unit()), inks.rim);
  lay(place, 0, inks.beam);
  if (filled <= 0) return;
  PAGES::Place part = place;
  part.w = std::round(place.w * filled * unit()) / unit();
  lay(part, 0, inks.fill);
}

void crest(GFX::Pass &pass) {
  const Beam &carrier = stood.place.beams[(stood.place.beams.size() - 1) / 2];
  const INK::Point middle = {
    .x = carrier.x + FIELD + stood.place.mark / 2,
    .y = carrier.y + carrier.h / 2};
  const Float lined = MARK::LINED / unit();
  const Flag holds = carrier.h >= lined * MARK::HIGH;
  MARK::draw(
    pass, middle, holds ? std::max(stood.place.mark, lined) : stood.place.mark);
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

auto LAUNCHER::BEAMS::unit() -> Float {
  const Float now = GFX::TEXT::GET::scale();
  return now > 0 ? now : 1.0f;
}

auto LAUNCHER::BEAMS::window() -> GUI::Extent {
  const GFX::Viewport viewport = GFX::WINDOWS::MAIN::viewport();
  return {
    .w = std::floor(viewport.w / unit()), .h = std::floor(viewport.h / unit())};
}

auto LAUNCHER::BEAMS::drawn() -> const Stand & { return stood; }

void LAUNCHER::BEAMS::refresh() {
  GUI::place(document, GFX::WINDOWS::MAIN::viewport());
  show(document, IDS::ROOT, GET::open());
  if (!GET::open()) return shape({});
  stood.moment = moment();
  stood.place = GET::place(stood.moment, window(), unit());
  write(stood);
  shape(areas(stood.place, unit()));
}

void LAUNCHER::BEAMS::draw(GFX::Pass &pass) {
  if (!GET::open()) return;
  for (const Beam &beam : stood.place.beams)
    lay({.x = beam.x, .y = beam.y, .w = beam.w, .h = beam.h}, beam.filled);
  for (const PAGES::Place &plate : plates(stood.place)) lay(plate, 0);
  INK::flush(pass);
  crest(pass);
  GUI::flush(document, pass);
}
