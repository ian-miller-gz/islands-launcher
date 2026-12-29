// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE::SEATS {
namespace {
constexpr Float MARGIN = 24;
constexpr Float GAP = 8;
constexpr Float TOP = 92;
constexpr Float FOOT = 16;
constexpr Float PITCH = 64, LOW = 48;
constexpr Float HELD = 296, OFFERED = 400, STATE = 504;
constexpr Float HEADS = 64;
constexpr Float DOOR = 128;
constexpr Float WIDE = 860;
constexpr Float STATUS = 232;
constexpr Float RIM = 1, BAR = 4;

struct Part {
  STRING::Hot name;
  Float x, y;
};

constexpr Part PARTS[] = {
  {IDS::CALLED, MARGIN, 10}, {IDS::DETAIL, MARGIN, 34},
  {IDS::HELD, HELD, 21},     {IDS::OFFERED, OFFERED, 21},
  {IDS::LINE, OFFERED, 42},  {IDS::ACT, -MARGIN, 14}};
constexpr Float GAUGE = 52;

void put(const String &id, Float x, Float y) {
  GUI::set(document, id.c_str(), GUI::Position{.x = x, .y = y});
}

void size(const String &id, Float wide, Float high) {
  GUI::set(document, id.c_str(), GUI::Extent{.w = wide, .h = high});
}

void seat(const Seats &seats, Whole at, Float width) {
  const Float above = top(seats, at);
  put(cell(IDS::RULE, at), MARGIN, above);
  size(cell(IDS::RULE, at), width - MARGIN * 2, RIM);
  put(cell(IDS::ROW, at), 0, above);
  size(cell(IDS::ROW, at), width, seats.pitch);
  for (const Part &part : PARTS)
    put(cell(part.name, at), part.x, part.y - seats.rise);
  put(cell(IDS::GAUGE, at), seats.state, GAUGE - seats.rise);
  size(cell(IDS::GAUGE, at), seats.reach - GAP, BAR);
}
}  // namespace
}  // namespace LAUNCHER::STORE::SEATS

auto LAUNCHER::STORE::SEATS::room() -> Room {
  const PAGES::Place &page = PAGES::GET::frame().page;
  return {.width = page.w, .height = page.h};
}

auto LAUNCHER::STORE::SEATS::measure(Room room, Whole rows) -> Seats {
  const Float high = std::max(room.height - TOP - FOOT, LOW);
  const Float door = room.width - MARGIN - DOOR;
  Seats seats = {.narrow = room.width < WIDE};
  seats.shown = std::min({rows, ROWS, static_cast<Whole>(high / LOW)});
  const auto count = static_cast<Float>(std::max<Whole>(seats.shown, 1));
  seats.pitch = std::clamp(std::floor(high / count), LOW, PITCH);
  seats.rise = (PITCH - seats.pitch) / 2;
  seats.foot = TOP + seats.pitch * static_cast<Float>(seats.shown) + FOOT;
  seats.state = seats.narrow ? door - STATUS : STATE;
  seats.name = (seats.narrow ? seats.state : HELD) - MARGIN - GAP;
  seats.reach = door - GAP - seats.state;
  return seats;
}

auto LAUNCHER::STORE::SEATS::top(const Seats &seats, Whole row) -> Float {
  return TOP + seats.pitch * static_cast<Float>(row);
}

void LAUNCHER::STORE::SEATS::place(const Seats &seats) {
  const Float width = room().width;
  put(IDS::TABLE, 0, 0);
  size(IDS::TABLE, width, seats.foot);
  put(IDS::HEADSTATE, seats.state, HEADS);
  put(IDS::TURN, 0, TOP);
  size(IDS::TURN, width, seats.foot - TOP - FOOT);
  for (Whole at = 0; at < seats.shown; at += 1) seat(seats, at, width);
}
