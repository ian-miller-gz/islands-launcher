// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::STRIP {
namespace {
struct Button {
  STRING::Hot bank, text;
  Flag on = false, still = false;
};

auto button(Whole at, const Button &given) -> Float {
  const String id = cell(given.bank, at);
  show(document, id, given.on);
  if (!given.on) return 0;
  GUI::set(document, id.c_str(), GUI::Text{TEXT::get(given.text)});
  GUI::set(
    document, id.c_str(),
    GUI::Style{given.still ? STYLES::STILL : STYLES::PLACE});
  return GUI::GET::extent(document, id.c_str()).w -
         GUI::GET::position(document, id.c_str()).x;
}

auto buttons(Whole at, const Run &run, const ENDINGS::Standing &row) -> Float {
  constexpr STRING::Hot CLEAR = "library.clear";
  const Flag pages = PAGES::GET::page(PAGES::LOGS) != nullptr;
  const Flag still = ENDINGS::GET::barred(run);
  drawn[at] = {.process = run.process, .act = still ? nullptr : row.run};
  return std::max(
    {button(at, {IDS::RUNFIRST, TEXT::RUNS::LOG, row.logged && pages}),
     button(at, {IDS::RUNSECOND, row.act, ENDINGS::GET::offered(run), still}),
     button(at, {IDS::RUNCLEAR, CLEAR, row.clears})});
}

void write(Whole at, const Run &run, const Shape &shape) {
  const ENDINGS::Standing &row = *ENDINGS::GET::standing(run);
  const String text = cell(IDS::RUNSTATE, at), name = cell(IDS::RUNNAME, at);
  const Float high = shape.rows.high;
  lay(at, high);
  const Float taken = buttons(at, run, row);
  const Float room =
    GUI::GET::measured(document, cell(IDS::RUN, at).c_str()).w -
    GUI::GET::position(document, text.c_str()).x - AIR -
    (high > ROW ? 0 : taken);
  const Whole letters = LAUNCHER::GET::columns(document, text, room);
  mark(cell(IDS::RUNMARK, at), row.mark);
  GUI::set(
    document, text.c_str(),
    GUI::Text{told(run, shape.named && !shape.split, letters)});
  show(document, name, shape.split);
  if (shape.split)
    GUI::set(
      document, name.c_str(), GUI::Text{LOGS::GET::called(run, letters)});
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::STRIP

void LAUNCHER::LIBRARY::STRIP::mark(const String &id, STRING::Hot style) {
  show(document, id, style != nullptr);
  if (style) GUI::set(document, id.c_str(), GUI::Style{style});
}

void LAUNCHER::LIBRARY::STRIP::refresh(const Shape &shape, const Place &place) {
  const Float step = place.row + BETWEEN;
  for (Whole at = 0; at < ROWS; at += 1) {
    const String id = cell(IDS::RUN, at);
    const Flag on = at < shape.order.size();
    show(document, id, on);
    drawn[at] = {};
    if (!on) continue;
    span(
      document, id.c_str(), place.strip + step * static_cast<Float>(at),
      place.row);
    write(at, runs[shape.order[at]], shape);
  }
}
