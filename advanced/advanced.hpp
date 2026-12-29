// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::ADVANCED {
constexpr STRING::Hot CORE = "cartridges/.core";

struct Row {
  String name;
  String directory;
  String release;
  String address;
  String leaf;
  Flag built = false, core = false;
  Flag added = false;
};

inline Vector<Row> rows;
inline String chosen;
inline Flag open = false;

void settle();

void enter(const String &leaf);

void refresh();
void leave();

auto click(const String &id) -> Flag;
void land(const String &id);

void take(const String &id);

auto key(const INPUT::KEYS::Event &event) -> Flag;

namespace GET {
auto placed() -> Whole;
auto picked() -> Row;
auto barred(const Row &row) -> String;
auto told(const Row &row) -> String;
}  // namespace GET
}  // namespace LAUNCHER::ADVANCED
