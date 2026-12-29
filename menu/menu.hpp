// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::MENU {
constexpr Whole MOST = 8, RULES = 2;

struct Act {
  String text;
  String bar = {};
  Flag parted = false;
  void (*run)(const String &subject) = nullptr;
};

struct Source {
  STRING::Hot page;
  auto (*subject)(const String &node) -> String;
  auto (*held)() -> String;
  auto (*name)(const String &subject) -> String;
  auto (*acts)(const String &subject) -> Vector<Act>;
  void (*choose)(const String &subject) = nullptr;
};

void poll();

void refresh();

auto key(const INPUT::KEYS::Event &event) -> Flag;

auto click(const String &id) -> Flag;

void take(const String &id);

void close();

namespace GET {
auto open() -> Flag;

auto place(
  GUI::Position at, GUI::Extent held, GUI::Extent plate, GUI::Extent window)
  -> GUI::Position;
}  // namespace GET
}  // namespace LAUNCHER::MENU

namespace LAUNCHER::LIBRARY {
extern const MENU::Source OFFERS;
}  // namespace LAUNCHER::LIBRARY

namespace LAUNCHER::STORE {
extern const MENU::Source OFFERS;
}  // namespace LAUNCHER::STORE

namespace LAUNCHER::LOGS {
extern const MENU::Source OFFERS;
}  // namespace LAUNCHER::LOGS
