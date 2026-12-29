// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "mark.internal.hpp"

namespace LAUNCHER::MARK {
namespace {
constexpr STRING::Hot FILE = "mark.yaml";
constexpr Char SPACE = ' ', EQUALS = '=';
constexpr Integer HEX = 16;
constexpr Whole DIGITS = 6;

using Fields = Map<String, String>;

Table held;

void complain(const String &fault) {
  LOGGER::get(CATEGORY).error(std::format("{} {}", FILE, fault));
}

auto fields(const String &value) -> Fields {
  Fields found;
  for (const String &part : STRING::split(value, SPACE))
    if (const auto at = part.find(EQUALS); at != String::npos)
      found[part.substr(0, at)] = part.substr(at + 1);
  return found;
}

template <typename Value, typename... Form>
auto number(const String &text, Value &value, Form... form) -> Flag {
  const auto *const end = text.data() + text.size();
  const auto [stopped, slip] =
    std::from_chars(text.data(), end, value, form...);
  return slip == std::errc() && stopped == end;
}

void take(
  Beams &beams, const Slider &slider, const String &name, const String &text) {
  Float value = 0;
  if (!number(text, value) || !std::isfinite(value))
    return complain(name + " is no number.");
  const Float near = std::clamp(value, slider.least, slider.most);
  if (near != value) complain(name + " is out of its range.");
  std::visit(
    [&](auto place) {
      using Kind = std::remove_reference_t<decltype(beams.*place)>;
      beams.*place = static_cast<Kind>(near);
    },
    slider.place);
}

void take(
  Inks &inks, const Tint &tint, const String &name, const String &text) {
  Whole digits = 0;
  if (text.size() != DIGITS || !number(text, digits, HEX))
    return complain(name + " is no colour.");
  inks.*tint.place = ink(digits);
}

template <typename Part>
void take(
  Part &part, const auto &rows, const String &group, const String &line) {
  const Fields given = fields(line);
  for (const auto &row : rows) {
    const String name = group + SPACE + row.name;
    const auto found = given.find(row.name);
    if (found == given.end())
      complain(name + " is absent.");
    else
      take(part, row, name, found->second);
  }
}
}  // namespace
}  // namespace LAUNCHER::MARK

void LAUNCHER::MARK::read(STRING::Hot assets) {
  held = {};
  asked = 0;
  seek(assets);
  IO::STREAMS::Input in(String(assets) + FILE);
  if (!in) return complain("cannot be read.");
  Fields lines;
  String line, key, value;
  while (std::getline(in, line))
    if (STRING::pair(line, key, value)) lines[key] = value;
  take(held.beams, SLIDERS, BEAMS, lines[BEAMS]);
  take(held.light, TINTS, LIGHT, lines[LIGHT]);
  take(held.dark, TINTS, DARK, lines[DARK]);
}

auto LAUNCHER::MARK::GET::table() -> const Table & { return held; }

auto LAUNCHER::MARK::GET::inks() -> const Inks & {
  return GUI::GET::theme() == GUI::DARK ? held.dark : held.light;
}
