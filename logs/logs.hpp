// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::LOGS {
inline GUI::Handle document = GUI::NONE;

constexpr Whole KEPT = 5, SLOTS = 16;
constexpr Float PERIOD = 0.25f;
constexpr Whole MOST = 1 << 20;
constexpr Whole OPENING = 12000;

struct Row {
  Whole from = 0, count = 0;
  Flag hung = false;
};

struct Text {
  String bytes;
  Whole read = 0;
  Whole left = 0;
  String opening;
  Vector<Row> rows;
  Whole columns = 0;
  Flag fresh = false;
};

struct Tab {
  Whole process = 0;
  String name, directory;
  String version;
  Whole copy = 1;
  Stage stage = Stage::STARTING;
  String path;
  Text text;
  Whole first = 0;
  Flag following = true;
  Flag seen = false;
  Flag finished = false;
  Float ended = 0;
};

inline Vector<Tab> tabs;

void settle();
void refresh();
auto click(const String &id) -> Flag;
auto key(const INPUT::KEYS::Event &event) -> Flag;
void poll();

void read(Tab &tab);

void show(const String &subject);
void close(Whole process);

namespace GET {
auto shown() -> const Tab *;
auto tab(const String &id) -> const Tab *;
auto running() -> Whole;
auto alarmed() -> Flag;
auto called(const Tab &tab) -> String;
auto called(const Run &run) -> String;
auto called(const Tab &tab, Whole letters) -> String;
auto called(const Run &run, Whole letters) -> String;
auto named(const Tab &tab) -> String;
auto standing(const Tab &tab) -> String;
}  // namespace GET
}  // namespace LAUNCHER::LOGS
