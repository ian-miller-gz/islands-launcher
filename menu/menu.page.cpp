// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../cartridge.hpp"
#include "menu.internal.hpp"

namespace LAUNCHER::MENU::PLATE {
namespace {
constexpr Float LEAST = 200, WIDEST = 480, SLACK = 56;
constexpr Float SIDE = 16, INSET = 4, MARGIN = 12;
constexpr Float TOP = 30, ROW = 32, FOOT = 4;
constexpr Float SLIP = 0.01f;
constexpr Whole LETTERS = 24;

const auto &document = CARDS::document;

auto wide(const String &label, const String &text) -> Float {
  return LAUNCHER::GET::advance(document, label) *
         static_cast<Float>(text.size());
}

auto width(const String &name, const Vector<Act> &acts) -> Float {
  const String row = item(IDS::ACTS, 0);
  Float most = std::max(LEAST, wide(IDS::NAME, name) + SIDE * 2);
  for (const Act &act : acts)
    most = std::max(
      most, wide(row + IDS::CELL::TEXT, act.text) +
              wide(row + IDS::CELL::BAR, act.bar) + SLACK);
  return std::min(std::ceil(most + SLIP), WIDEST);
}

void write(Whole at, const Act &act, Float room) {
  const String id = item(IDS::ACTS, at);
  const String text = id + IDS::CELL::TEXT, bar = id + IDS::CELL::BAR;
  show(document, id, true);
  GUI::set(document, id.c_str(), GUI::Extent{.w = room - INSET * 2, .h = ROW});
  GUI::set(document, text.c_str(), GUI::Text{act.text});
  const String reason = LAUNCHER::GET::fitted(
    document, bar, act.bar, room - SLACK - wide(text, act.text));
  GUI::set(document, bar.c_str(), GUI::Text{reason});
  GUI::set(
    document, bar.c_str(),
    GUI::Extent{
      .w = wide(bar, reason), .h = GUI::GET::size(document, bar.c_str())});
}

void part(const Vector<Act> &acts, Float room) {
  Whole drawn = 0;
  for (Whole at = 0; at < acts.size() && drawn < RULES; at += 1) {
    if (!acts[at].parted) continue;
    const String id = cell(IDS::RULE, drawn);
    show(document, id, true);
    lower(document, id.c_str(), TOP + ROW * static_cast<Float>(at));
    GUI::set(document, id.c_str(), GUI::Extent{.w = room - MARGIN * 2, .h = 1});
    drawn += 1;
  }
  for (; drawn < RULES; drawn += 1)
    show(document, cell(IDS::RULE, drawn), false);
}
}  // namespace
}  // namespace LAUNCHER::MENU::PLATE

void LAUNCHER::MENU::PLATE::raise(
  const String &name, const Vector<Act> &acts, const Point &point,
  Flag marked) {
  const String title = LAUNCHER::GET::shortened(name, LETTERS);
  const Whole rows = std::min(acts.size(), MOST);
  const GUI::Extent plate = {
    .w = width(title, acts), .h = TOP + ROW * static_cast<Float>(rows) + FOOT};
  GUI::set(document, IDS::PLATE, plate);
  GUI::set(
    document, IDS::PLATE, GET::place(point.at, point.held, plate, window()));
  GUI::set(document, IDS::NAME, GUI::Text{title});
  GUI::set(document, IDS::ACTS, GUI::Rows{rows});
  GUI::set(document, IDS::ACTS, GUI::Cursor{marked ? 0 : GUI::Cursor::NONE});
  GUI::set(document, IDS::ACTS, GUI::Scroll{0});
  for (Whole at = 0; at < rows; at += 1) write(at, acts[at], plate.w);
  for (Whole at = rows; at < MOST; at += 1)
    show(document, item(IDS::ACTS, at), false);
  part(acts, plate.w);
  dress(acts);
  show(document, IDS::PLATE, true);
  show(document, IDS::GROUND, true);
}
