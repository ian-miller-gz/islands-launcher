// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr Float HIGH = 32, UNDER = 3, RIM = 12, CROSS = 16, NAMED = 30;
constexpr Float RULE = 52, FIRST = 12;
constexpr STRING::Hot CLOSE = "logs.close";

auto over(const Tab &tab) -> Flag { return tab.finished; }

auto crowded() -> Vector<Whole> {
  Vector<Whole> found;
  const Tab *shown = GET::shown();
  for (Whole at = 0; at < tabs.size(); at += 1) found.push_back(at);
  for (const Flag ended : {true, false})
    for (Whole at = 0; at < found.size() && found.size() > SLOTS;) {
      const Tab &tab = tabs[found[at]];
      if (&tab != shown && over(tab) == ended)
        found.erase(found.begin() + static_cast<std::ptrdiff_t>(at));
      else
        at += 1;
    }
  return found;
}

auto wanted(const Tab &tab) -> Float {
  const String text = LAUNCHER::GET::plain(GET::called(tab));
  const Float letters = static_cast<Float>(text.size());
  return NAMED + RIM + (over(tab) ? CROSS : 0) +
         letters * LAUNCHER::GET::advance(document, cell(IDS::TABNAME, 0));
}

auto titled(const String &label, const Tab &tab, Float room) -> String {
  return GET::called(tab, LAUNCHER::GET::columns(document, label, room));
}

auto marked(const Tab &tab) -> STRING::Hot {
  if (tab.stage == Stage::FELL) return STYLES::RING;
  return over(tab) ? nullptr : STYLES::MARK;
}

void mark(Whole slot, STRING::Hot style) {
  const String id = cell(IDS::TABMARK, slot);
  LAUNCHER::show(document, id, style != nullptr);
  if (style != nullptr) GUI::set(document, id.c_str(), GUI::Style{style});
}

void write(Whole slot, const Tab &tab, const Seat &seat) {
  const String id = cell(IDS::TAB, slot), name = cell(IDS::TABNAME, slot);
  const Flag shown = &tab == GET::shown();
  const Float room = seat.w - NAMED - (over(tab) ? CROSS : 0) - UNDER;
  GUI::set(document, id.c_str(), GUI::Position{.x = seat.x, .y = seat.y});
  GUI::set(document, id.c_str(), GUI::Extent{.w = seat.w, .h = HIGH});
  GUI::set(
    document, id.c_str(), GUI::Style{shown ? STYLES::SELECTED : STYLES::PLACE});
  GUI::set(document, name.c_str(), GUI::Text{titled(name, tab, room)});
  mark(slot, marked(tab));
  const String cross = cell(IDS::TABCLOSE, slot);
  LAUNCHER::show(document, cross, over(tab));
  GUI::set(document, cross.c_str(), GUI::Text{TEXT::get(CLOSE)});
  if (!shown) return;
  GUI::set(
    document, IDS::TABLINE, GUI::Position{.x = seat.x, .y = seat.y + HIGH});
  GUI::set(document, IDS::TABLINE, GUI::Extent{.w = seat.w, .h = UNDER});
}
}  // namespace
}  // namespace LAUNCHER::LOGS

auto LAUNCHER::LOGS::strip() -> Float {
  const Vector<Whole> slots = crowded();
  Vector<Float> widths;
  for (const Whole at : slots) widths.push_back(wanted(tabs[at]));
  const Vector<Seat> seats = GET::places(widths, PAGES::GET::frame().log.w);
  for (Whole slot = 0; slot < SLOTS; slot += 1) {
    const Flag on = slot < slots.size();
    nodes[slot] = on ? tabs[slots[slot]].process : 0;
    LAUNCHER::show(document, cell(IDS::TAB, slot), on);
    if (on) write(slot, tabs[slots[slot]], seats[slot]);
  }
  return RULE + (seats.empty() ? 0 : seats.back().y - FIRST);
}
