// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr Whole HALF = 2;

struct Stood {
  Whole process = 0, seat = 0, generation = 0;
};

Stood stood;
Flag pressed = false;

auto tail(Whole rows, Whole window) -> Whole {
  return rows > window ? rows - window : 0;
}

auto window() -> Whole {
  return std::max<Whole>(GUI::GET::window(document, IDS::LINES), 1);
}

auto same(const Tab &tab) -> Flag {
  return stood.process == tab.process &&
         stood.generation == GUI::GET::generation(document);
}
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::press() { pressed = true; }

void LAUNCHER::LOGS::scroll(Tab &tab) {
  const Flag still = std::exchange(pressed, false);
  const Whole rows = tab.text.rows.size();
  if (!same(tab) || rows == 0) return;
  const Whole cursor = GUI::GET::cursor(document, IDS::LINES);
  const Whole now = GUI::GET::first(document, IDS::LINES);
  const Whole first =
    still || cursor == stood.seat
      ? now
      : LAUNCHER::GET::turned(tab.first, stood.seat, cursor, rows, window());
  const Flag moved = first != tab.first;
  tab.first = first;
  if (moved) tab.following = false;
  if (first >= tail(rows, window())) tab.following = true;
}

void LAUNCHER::LOGS::stand(Tab &tab) {
  const Vector<Row> &rows = tab.text.rows;
  const Whole seen = window(), last = tail(rows.size(), seen);
  tab.first = tab.following ? last : std::min(tab.first, last);
  const Whole seat = tab.first + std::min(seen, rows.size()) / HALF;
  GUI::set(document, IDS::LINES, GUI::Rows{rows.size()});
  GUI::set(document, IDS::LINES, GUI::Scroll{tab.first});
  GUI::set(document, IDS::LINES, GUI::Cursor{seat});
  for (Whole at = 0; at < seen; at += 1) {
    const Whole row = tab.first + at;
    GUI::set(
      document, item(IDS::LINES, at).c_str(),
      GUI::Text{
        row < rows.size() ? GET::drawn(tab.text, rows[row]) : String()});
  }
  stood = {
    .process = tab.process,
    .seat = seat,
    .generation = GUI::GET::generation(document)};
}
