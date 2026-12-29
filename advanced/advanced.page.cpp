// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace LAUNCHER::ADVANCED {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot OPENED = "advanced.opened", CLOSED = "advanced.closed";

constexpr TEXT::Label LABELS[] = {
  {IDS::CAPTION, "advanced.name"},
  {IDS::ABOUT, "advanced.note"},
  {IDS::JOIN, "advanced.add"},
  {IDS::FORGET, "advanced.forget"},
  {IDS::SOURCES, "advanced.sources"}};

constexpr STRING::Hot GAP = "  ";
constexpr Float EDGE = 24;
constexpr Float CORED = 248, ADDED = 192;

void widen() {
  for (const STRING::Hot id : {IDS::PROGRAMS, IDS::JOIN}) {
    auto extent = GUI::GET::extent(document, id);
    extent.w = GET::breadth().list;
    GUI::set(document, id, extent);
  }
  slide(document, IDS::PART, GET::breadth().part);
}

void write(STRING::Hot id, const String &text, Float room) {
  GUI::set(
    document, id, GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}

}  // namespace
}  // namespace LAUNCHER::ADVANCED

void LAUNCHER::ADVANCED::part(const Row &row) {
  const Float whole = SETTINGS::GET::room().width - GET::breadth().part - EDGE;
  const Float buttons = CORES::owns(row) ? CORED : 0;
  const Float room = whole - (row.added ? ADDED : buttons);
  write(
    IDS::SUBJECT, row.name + (row.release.empty() ? "" : GAP + row.release),
    room);
  write(IDS::ADDRESS, row.address, room);
  write(IDS::TOLD, GET::told(row), whole);
  show(document, IDS::FORGET, row.added);
  GUI::set(
    document, IDS::FORGET,
    GUI::Style{STORE::GET::running() ? STYLES::STILL : STYLES::PLACE});
  show(document, IDS::SOURCES, !row.leaf.empty());
}

void LAUNCHER::ADVANCED::refresh() {
  TEXT::lay(document, LABELS);
  GUI::set(document, IDS::SIGN, GUI::Text{TEXT::get(open ? OPENED : CLOSED)});
  show(document, IDS::BODY, open);
  if (!open) return;
  follow();
  widen();
  list();
  const Row row = GET::picked();
  part(row);
  CORES::refresh(row);
  MENU::refresh(row);
  SETUP::refresh();
}
