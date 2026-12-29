// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::SETTINGS {
namespace {
constexpr Float WIDEST = 960;
constexpr Float TALL = 56, SHORT = 48;
constexpr Float RIM = 8;
constexpr Float HEADING = 48, BODY = 320;
constexpr Float NARROW = 860, STATED = 300, EDGE = 24, GAP = 8;
constexpr Float BUTTONS = 332;

constexpr STRING::Hot EVERY[] = {IDS::THEME,   IDS::GROUND, IDS::SOLID,
                                 IDS::RELEASE, IDS::CHECK,  IDS::PREVIOUS,
                                 IDS::ISLANDS};

auto foot(Float pitch) -> Float {
  return RIM * 2 + pitch * static_cast<Float>(GET::rows().size());
}

auto fits(Room room, Float pitch) -> Flag {
  return foot(pitch) + PAGES::AIR + BODY <= room.height;
}

void size(STRING::Hot id, Float top, Room room) {
  lower(document, id, top);
  GUI::set(document, id, GUI::Extent{.w = room.width, .h = room.height});
}

void rows(const Place &place) {
  for (const STRING::Hot id : EVERY)
    show(document, String(id) + IDS::ROW, false);
  Float top = RIM;
  for (const Row &row : GET::rows()) {
    const String id = String(row.id) + IDS::ROW;
    show(document, id, true);
    lower(document, id.c_str(), top);
    top += place.pitch;
  }
}

void returned() {
  const Flag narrow = GET::narrow();
  const Flag said = GUI::GET::visibility(document, IDS::RETURNED) &&
                    !GUI::GET::text(document, IDS::RETURNED).empty();
  slide(document, IDS::RETURNED, narrow ? EDGE : STATED);
  show(document, String(IDS::ISLANDS) + IDS::NOTE, !(narrow && said));
}
}  // namespace
}  // namespace LAUNCHER::SETTINGS

auto LAUNCHER::SETTINGS::GET::room() -> Room {
  const PAGES::Place &page = PAGES::GET::frame().page;
  return {.width = std::min(page.w, WIDEST), .height = page.h};
}

auto LAUNCHER::SETTINGS::GET::narrow() -> Flag { return room().width < NARROW; }

auto LAUNCHER::SETTINGS::GET::reach(const Row &row) -> Float {
  const Float width = room().width;
  if (!row.values.empty()) return width - BUTTONS - EDGE - GAP;
  if (!GUI::GET::visibility(document, IDS::RETURNED)) return width - EDGE * 2;
  return (narrow() ? width : STATED) - EDGE - GAP;
}

auto LAUNCHER::SETTINGS::GET::place(Room room, Flag open) -> Place {
  const Float pitch = fits(room, TALL) ? TALL : SHORT;
  const Flag folded = open && !fits(room, SHORT);
  const Float advanced = folded ? 0 : foot(pitch) + PAGES::AIR;
  return {
    .pitch = pitch,
    .foot = foot(pitch),
    .advanced = advanced,
    .body = open ? std::min(BODY, room.height - advanced) : HEADING,
    .folded = folded};
}

void LAUNCHER::SETTINGS::stand() {
  const Room room = GET::room();
  const Place place = GET::place(room, ADVANCED::open);
  show(document, IDS::CHOICES, !place.folded);
  size(IDS::CHOICES, 0, {.width = room.width, .height = place.foot});
  rows(place);
  returned();
  show(document, IDS::ADVANCED, !EDITION::GET::limited());
  size(
    IDS::ADVANCED, place.advanced, {.width = room.width, .height = place.body});
}
