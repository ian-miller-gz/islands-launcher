// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::LIBRARY {
inline GUI::Handle document = GUI::NONE;

constexpr Whole ROWS = 3;
constexpr Float INDENT = 14, STEM = 17;
constexpr Float SIDE = 24, ROW = 32, BETWEEN = 4;

struct Rows {
  Whole count = 0;
  Float high = ROW;
};

struct Room {
  Float width = 0, height = 0;
};

struct Place {
  Float logo = 0, picture = 0, version = 0, summary = 0, state = 0, acts = 0,
        strip = 0, foot = 0;
  Float row = 0;
  Float leave = 0, reason = 0;
  Flag tight = false;
  GUI::Extent view;
};

void settle();
void refresh();
auto click(const String &id) -> Flag;
void land(const String &id);
void take(const String &id);
void poll();

auto start(const Entry &entry) -> Flag;

void mark();

namespace GET {
auto room() -> Room;
auto place(
  Room room, GUI::Extent logo, GUI::Extent picture, Whole lines, Rows runs)
  -> Place;
auto tight(Room room) -> Flag;
auto fitted(GUI::Extent own, GUI::Extent room) -> GUI::Extent;
auto logo(GUI::Extent own) -> GUI::Extent;
auto runs(const String &directory) -> Vector<Whole>;
auto barred(const Entry &entry) -> String;
}  // namespace GET
}  // namespace LAUNCHER::LIBRARY
