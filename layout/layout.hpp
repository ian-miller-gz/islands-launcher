// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

namespace LAUNCHER {

struct Click {
  STRING::Hot id;
  void (*run)();
};

struct Bank {
  STRING::Hot name;
  Whole count;
  void (*run)(Whole at);
};

auto pressed(std::span<const Click> clicks, const String &id) -> Flag;
auto pressed(std::span<const Bank> banks, const String &id) -> Flag;

auto cell(STRING::Hot bank, Whole at) -> String;
auto item(STRING::Hot list, Whole at) -> String;

void slide(GUI::Handle document, STRING::Hot id, Float x);
void lower(GUI::Handle document, STRING::Hot id, Float y);
void span(GUI::Handle document, STRING::Hot id, Float y, Float height);

void show(GUI::Handle document, const String &id, Flag on);

void lean(GUI::Handle document, const String &id, const String &text);

void fill(GUI::Handle document, STRING::Hot list, const Vector<String> &texts);

namespace GET {
constexpr auto octet(Byte part) -> Whole {
  constexpr Whole MOST = 0xff;
  return static_cast<Whole>(part) & MOST;
}

auto advance(GUI::Handle document, const String &label) -> Float;
auto columns(GUI::Handle document, const String &label, Float room) -> Whole;
auto fitted(
  GUI::Handle document, const String &label, const String &text, Float room)
  -> String;
auto shortened(const String &text, Whole columns) -> String;
auto folded(const String &text, Whole columns, Whole most) -> Vector<String>;
auto plain(const String &text) -> String;
auto turned(Whole first, Whole seat, Whole cursor, Whole rows, Whole window)
  -> Whole;
auto struck(const INPUT::KEYS::Event &event, Whole letter) -> Flag;
}  // namespace GET
}  // namespace LAUNCHER

namespace LAUNCHER::STYLES {
constexpr STRING::Hot SHEET = "sheet";
constexpr STRING::Hot CARD = "card";
constexpr STRING::Hot ENTRY = "entry";
constexpr STRING::Hot PLACE = "place";
constexpr STRING::Hot CALL = "call";
constexpr STRING::Hot INK = "ink";
constexpr STRING::Hot SELECTED = "selected";
constexpr STRING::Hot STILL = "still";
constexpr STRING::Hot PLATE = "plate";
constexpr STRING::Hot LEAF = "leaf";
constexpr STRING::Hot POST = "post";
constexpr STRING::Hot SLAT = "slat";
constexpr STRING::Hot TRACE = "trace";
constexpr STRING::Hot UNFOLDED = "unfolded";
constexpr STRING::Hot MUTED = "muted";
constexpr STRING::Hot SECOND = "second";
constexpr STRING::Hot RIM = "rim";
constexpr STRING::Hot BAR = "bar";
constexpr STRING::Hot MARK = "mark";
constexpr STRING::Hot RING = "ring";
constexpr STRING::Hot DROP = "drop";
constexpr STRING::Hot GAUGE = "gauge";
constexpr STRING::Hot FAULT = "fault";
}  // namespace LAUNCHER::STYLES
