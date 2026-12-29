// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::SETTINGS {
inline GUI::Handle document = GUI::NONE;

constexpr STRING::Hot SOLID = "solid";
constexpr STRING::Hot CHECK = "check";
constexpr STRING::Hot PREVIOUS = "previous";
constexpr STRING::Hot GROUND = "background";
constexpr STRING::Hot MOVING = "moving", STILL = "still";

struct Row {
  STRING::Hot id;
  STRING::Hot key;
  Vector<STRING::Hot> values;
  Flag edition = false;
  auto (*held)() -> String = nullptr;
  void (*take)(const String &value) = nullptr;
  auto (*told)() -> String = nullptr;
  auto (*barred)() -> Flag = nullptr;
};

void settle();
void refresh();
void leave();
auto click(const String &id) -> Flag;
void land(const String &id);
void take(const String &id);
void commit(const String &id);
auto key(const INPUT::KEYS::Event &event) -> Flag;

void poll();

void stand();

void write();

void dress();

void keep(const String &value);

struct Room {
  Float width = 0, height = 0;
};

struct Place {
  Float pitch = 0, foot = 0, advanced = 0, body = 0;
  Flag folded = false;
};

namespace GET {
auto rows() -> const Vector<Row> &;
auto held(const Row &row) -> String;
auto still() -> Flag;
auto solid() -> Flag;
auto room() -> Room;
auto narrow() -> Flag;
auto place(Room room, Flag open) -> Place;
auto reach(const Row &row) -> Float;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::SETTINGS
