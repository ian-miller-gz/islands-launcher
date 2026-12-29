// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::MENU::PLATE {
struct Point {
  GUI::Position at;
  GUI::Extent held = {};
};

void raise(
  const String &name, const Vector<Act> &acts, const Point &point, Flag marked);

void dress(const Vector<Act> &acts);

void hide();

auto window() -> GUI::Extent;
}  // namespace LAUNCHER::MENU::PLATE

namespace LAUNCHER::MENU {
auto raise(const String &node, const PLATE::Point &point, Flag marked = false)
  -> Flag;

namespace GET {
auto source() -> const Source *;

auto owner(const Source &source, const String &node) -> String;
}  // namespace GET
}  // namespace LAUNCHER::MENU
