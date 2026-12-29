// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot SHARE = "beams.share";
constexpr Float RING = 4;
constexpr Float AIR = 16, HUNDRED = 100, SLIP = 0.01f;

constexpr TEXT::Label LABELS[] = {
  {IDS::NAME, "beams.name"},
  {IDS::CANCEL, "beams.cancel"},
  {IDS::HIDE, "beams.hide"}};

void put(STRING::Hot id, GUI::Position at) {
  GUI::set(document, id, at);
  GUI::set(document, id, MARK::GET::inks().thread);
}

void put(STRING::Hot id, const PAGES::Place &plate) {
  show(document, id, plate.w > 0);
  if (plate.w <= 0) return;
  GUI::set(
    document, id, GUI::Position{.x = plate.x + RING, .y = plate.y + RING});
  GUI::set(
    document, id,
    GUI::Extent{.w = plate.w - RING * 2, .h = plate.h - RING * 2});
}

auto hundredths(Float share) -> Whole {
  return static_cast<Whole>(std::floor(share * HUNDRED + SLIP));
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

void LAUNCHER::BEAMS::write(const Stand &stand) {
  const Place &place = stand.place;
  TEXT::lay(document, LABELS);
  const String share = TEXT::fill(SHARE, hundredths(stand.moment.share));
  const Float wide = LAUNCHER::GET::advance(document, IDS::SHARE) *
                     static_cast<Float>(share.size());
  const Float west = place.share.x - wide;
  const Float room = west - AIR - place.step.x;
  GUI::set(document, IDS::SHARE, GUI::Text{share});
  GUI::set(
    document, IDS::STEP,
    GUI::Text{LAUNCHER::GET::fitted(
      document, IDS::STEP, step(stand.moment.share), room)});
  put(IDS::NAME, place.name);
  put(IDS::STEP, place.step);
  put(IDS::SHARE, GUI::Position{.x = west, .y = place.share.y});
  put(IDS::CANCEL, place.cancel);
  put(IDS::HIDE, place.hide);
}
