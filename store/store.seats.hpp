// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE::SEATS {
constexpr Whole ROWS = 9;

inline Whole above = 0;

struct Room {
  Float width = 0, height = 0;
};

struct Seats {
  Flag narrow = false;
  Whole shown = 0;
  Float pitch = 0;
  Float rise = 0;
  Float foot = 0;
  Float name = 0;
  Float state = 0;
  Float reach = 0;
};

auto room() -> Room;
auto measure(Room room, Whole rows) -> Seats;
auto top(const Seats &seats, Whole row) -> Float;

void place(const Seats &seats);

void turn(const Seats &seats, Whole rows);
void press();

void tell(const Seats &seats, Whole at, const String &leaf);
}  // namespace LAUNCHER::STORE::SEATS
