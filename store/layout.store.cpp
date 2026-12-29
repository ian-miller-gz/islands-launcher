// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot BOTH = "store.versions";
constexpr STRING::Hot ONE = "store.available";
constexpr Float VERSION = 96;

constexpr TEXT::Label LABELS[] = {
  {IDS::AGAIN, "known.again"},
  {IDS::HEADNAME, "store.head.name"},
  {IDS::HEADHELD, "store.head.held"},
  {IDS::HEADOFFERED, "store.head.offered"},
  {IDS::HEADSTATE, "store.head.state"}};

constexpr STRING::Hot HEADS[] = {IDS::HEADHELD, IDS::HEADOFFERED};
constexpr STRING::Hot COLUMNS[] = {IDS::HELD, IDS::OFFERED, IDS::LINE};

void write(STRING::Hot part, Whole at, const String &text, Float room) {
  const String id = cell(part, at);
  GUI::set(
    document, id.c_str(),
    GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}

auto detail(const Cells &cells, Flag narrow) -> String {
  const String &held = cells.held, &offered = cells.offered;
  if (!narrow || (held.empty() && offered.empty())) return cells.detail;
  if (held.empty()) return TEXT::fill(ONE, offered);
  if (offered.empty() || offered == held) return held;
  return TEXT::fill(BOTH, held, offered);
}

void write(const SEATS::Seats &seats, Whole at) {
  const Cells cells = GET::cells(SEATS::above + at);
  write(IDS::CALLED, at, cells.name, seats.name);
  write(IDS::DETAIL, at, detail(cells, seats.narrow), seats.name);
  write(IDS::HELD, at, cells.held, VERSION);
  write(IDS::OFFERED, at, cells.offered, VERSION);
  write(IDS::LINE, at, cells.line, VERSION);
  for (const STRING::Hot column : COLUMNS)
    show(document, cell(column, at), !seats.narrow);
  SEATS::tell(seats, at, cells.leaf);
}
}  // namespace
}  // namespace LAUNCHER::STORE

void LAUNCHER::STORE::refresh() {
  const Whole rows = GET::rows();
  const SEATS::Seats seats = SEATS::measure(SEATS::room(), rows);
  TEXT::lay(document, LABELS);
  KNOWN::tell();
  EVERYTHING::refresh();
  for (const STRING::Hot head : HEADS) show(document, head, !seats.narrow);
  SEATS::place(seats);
  SEATS::turn(seats, rows);
  for (Whole at = 0; at < SEATS::ROWS; at += 1) {
    show(document, cell(IDS::ROW, at), at < seats.shown);
    show(document, cell(IDS::RULE, at), at < seats.shown);
    if (at < seats.shown) write(seats, at);
  }
}
