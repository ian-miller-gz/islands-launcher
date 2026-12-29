// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::STRIP {
namespace {
constexpr STRING::Hot BLANK = "  ";
constexpr Float TALL = 60, LINE = 18;

auto mixed(const Vector<Whole> &order, const String &name) -> Flag {
  return std::ranges::any_of(
    order, [&](Whole at) { return LOGS::GET::called(runs[at]) != name; });
}

auto longest(const Shape &shape) -> Whole {
  Whole letters = 0;
  for (const Whole at : shape.order)
    letters = std::max(letters, told(runs[at], shape.named).size());
  return letters;
}

auto columns(Float taken) -> Whole {
  const String text = cell(IDS::RUNSTATE, 0);
  const Float room = GET::room().width - SIDE * 2 - AIR - taken -
                     GUI::GET::position(document, text.c_str()).x;
  return LAUNCHER::GET::columns(document, text, room);
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::STRIP

auto LAUNCHER::LIBRARY::STRIP::told(const Run &run, Flag named, Whole letters)
  -> String {
  const String standing = TEXT::get(ENDINGS::GET::standing(run)->text);
  const Whole taken = standing.size() + String(BLANK).size();
  if (letters == 0) return {};
  if (!named || letters <= taken)
    return LAUNCHER::GET::shortened(standing, letters);
  return standing + BLANK + LOGS::GET::called(run, letters - taken);
}

auto LAUNCHER::LIBRARY::STRIP::shape(const Entry &entry) -> Shape {
  Shape shape = {.order = GET::runs(entry.directory)};
  shape.order.resize(std::min(shape.order.size(), ROWS));
  shape.named = mixed(shape.order, entry.name);
  const Whole letters = longest(shape);
  shape.split = shape.named && letters > columns(0);
  const Flag high = GET::tight(GET::room()) || letters > columns(reach());
  shape.rows = {
    .count = shape.order.size(),
    .high = shape.split ? TALL + LINE
            : high      ? TALL
                        : ROW};
  return shape;
}
