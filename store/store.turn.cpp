// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE::SEATS {
namespace {
constexpr Whole HALF = 2;

Whole seat = 0;
Whole generation = GUI::NONE;
Flag still = false;

auto turned(Whole rows, Whole window) -> Whole {
  const Whole cursor = GUI::GET::cursor(document, IDS::TURN);
  if (std::exchange(still, false) || cursor == seat)
    return GUI::GET::first(document, IDS::TURN);
  return LAUNCHER::GET::turned(above, seat, cursor, rows, window);
}

void stand(const Seats &seats, Whole rows) {
  GUI::set(document, IDS::TURN, GUI::Pitch{seats.pitch});
  GUI::set(document, IDS::TURN, GUI::Rows{rows});
  GUI::set(document, IDS::TURN, GUI::Cursor{seat});
  GUI::set(document, IDS::TURN, GUI::Scroll{above});
}
}  // namespace
}  // namespace LAUNCHER::STORE::SEATS

void LAUNCHER::STORE::SEATS::press() { still = true; }

void LAUNCHER::STORE::SEATS::turn(const Seats &seats, Whole rows) {
  const Whole now = GUI::GET::generation(document);
  const Flag more = rows > seats.shown;
  if (more && generation == now) above = turned(rows, seats.shown);
  above = std::min(above, rows - seats.shown);
  seat = above + seats.shown / HALF;
  generation = more ? now : GUI::NONE;
  show(document, IDS::TURN, more);
  if (more) stand(seats, rows);
}
