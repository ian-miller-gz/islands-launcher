// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY {
namespace {
constexpr Float LIST = 272, GAP = 16;
constexpr GUI::Extent MARK = {.w = 240, .h = 64};
constexpr Float TOP = 60, UNDER = 12;
constexpr Float VERSION = 28, LINE = 22, STATE = 24, ACTS = 48;
constexpr Float TIGHT = 560;
constexpr Float NEXT = 8, APART = 10, FOOT = 16;
constexpr Float LEAVE = 36, DROP = 6, LEVEL = 9;
constexpr Float LEAST = 120;
constexpr Float SLIP = 0.01f;

auto below(Room room, Float top, Whole lines, Rows runs) -> Place {
  const auto rows = static_cast<Float>(std::max<Whole>(runs.count, 1));
  Place place = {.version = top, .row = runs.high, .tight = GET::tight(room)};
  place.summary = place.version + VERSION + NEXT;
  place.state = place.summary + LINE * static_cast<Float>(lines) + APART;
  place.acts = place.state + STATE + NEXT;
  const Float under = place.acts + ACTS + NEXT;
  place.leave = place.tight ? under : place.acts + DROP;
  place.reason = place.tight ? under + LEVEL : place.state;
  place.strip = (place.tight ? under + LEAVE : place.acts + ACTS) + UNDER;
  place.foot = place.strip + (place.row + BETWEEN) * rows - BETWEEN + FOOT;
  return place;
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY

auto LAUNCHER::LIBRARY::GET::room() -> Room {
  const PAGES::Place &page = PAGES::GET::frame().page;
  return {
    .width = std::max(page.w - LIST - GAP, 0.0f),
    .height = std::max(page.h, 0.0f)};
}

auto LAUNCHER::LIBRARY::GET::tight(Room room) -> Flag {
  return room.width - SIDE * 2 < TIGHT;
}

auto LAUNCHER::LIBRARY::GET::fitted(GUI::Extent own, GUI::Extent room)
  -> GUI::Extent {
  if (own.w <= 0 || own.h <= 0 || room.w <= 0 || room.h <= 0) return {};
  const Float scale = std::min({1.0f, room.w / own.w, room.h / own.h});
  return {
    .w = std::floor(own.w * scale + SLIP),
    .h = std::floor(own.h * scale + SLIP)};
}

auto LAUNCHER::LIBRARY::GET::logo(GUI::Extent own) -> GUI::Extent {
  return fitted(own, MARK);
}

auto LAUNCHER::LIBRARY::GET::place(
  Room room, GUI::Extent logo, GUI::Extent picture, Whole lines, Rows runs)
  -> Place {
  const Float lowest = TOP + MARK.h + UNDER;
  const Flag marked =
    logo.h > 0 && below(room, lowest, lines, runs).foot <= room.height;
  const Float top = marked ? lowest : TOP;
  const Float left = room.height - below(room, top + UNDER, lines, runs).foot;
  const GUI::Extent view =
    left < LEAST ? GUI::Extent{}
                 : fitted(picture, {.w = room.width - SIDE * 2, .h = left});
  Place place =
    below(room, view.h > 0 ? top + view.h + UNDER : top, lines, runs);
  place.logo = marked ? TOP : 0;
  place.picture = view.h > 0 ? top : 0;
  place.view = view;
  return place;
}
