// SPDX-License-Identifier: AGPL-3.0-or-later
#include <charconv>

#include "../cartridge.hpp"

namespace LAUNCHER::WIDE {
namespace {
constexpr STRING::Hot USAGE = "usage: wide [<w> <h> [whole]]";
constexpr STRING::Hot FULL = "whole";
constexpr Whole STANDING = 1, SIZED = 3, COVERING = 4;
constexpr Whole ACROSS = 1, DOWN = 2, MODE = 3;

auto read(const String &text, Float &side) -> Flag {
  Whole units = 0;
  const auto *const end = text.data() + text.size();
  const auto [stopped, slip] = std::from_chars(text.data(), end, units);
  side = static_cast<Float>(units);
  return slip == std::errc() && stopped == end;
}

void answer(SHELL::Session &session) {
  const auto &given = session.arguments;
  if (given.size() == STANDING)
    return session.print(PAGES::GET::told(PAGES::GET::frame()));
  const Flag whole = given.size() == COVERING && given[MODE] == FULL;
  GUI::Extent window;
  if (
    (given.size() != SIZED && !whole) || !read(given[ACROSS], window.w) ||
    !read(given[DOWN], window.h))
    return session.print(USAGE);
  session.print(PAGES::GET::told(GET::frame(window, whole)));
}
}  // namespace
}  // namespace LAUNCHER::WIDE

auto LAUNCHER::WIDE::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"wide", "",
     answer}};
  return table;
}
