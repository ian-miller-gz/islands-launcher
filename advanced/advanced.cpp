// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace LAUNCHER::ADVANCED {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr Float REST = 0.5f;
Float forgotten = -REST;

void turn() {
  open = !open;
  MENU::fold();
  if (open) settle();
}

void add() { SOURCES::CARD::ask({}, IDS::JOIN); }
void ask() { SOURCES::CARD::ask(GET::picked().leaf, IDS::SOURCES); }

void forget() {
  const Row row = GET::picked();
  const Float now = CLOCK::GET::elapsed();
  if (!row.added || now - forgotten < REST) return;
  const Whole at = GET::placed();
  const String became = STORE::forget(row.leaf);
  if (became == TEXT::BARRED::BUSY) return;
  noted = became;
  forgotten = now;
  settle();
  if (!rows.empty())
    chosen = rows[std::min<Whole>(at, rows.size() - 1)].directory;
  mark();
}

constexpr Click CLICKS[] = {
  {IDS::HEADING, turn},        {IDS::JOIN, add},
  {IDS::SOURCES, ask},         {IDS::FORGET, forget},
  {IDS::LINE, MENU::turn},     {IDS::CORELAUNCH, CORES::launch},
  {IDS::CORESTOP, CORES::stop}};

constexpr Bank BANKS[] = {
  {IDS::LINE, MENU::ENTRIES, MENU::choose},
  {IDS::BOX, SETUP::BOXES, [](Whole at) { SETUP::tick(chosen, at); }}};
}  // namespace
}  // namespace LAUNCHER::ADVANCED

void LAUNCHER::ADVANCED::mark() {
  const Whole at = GET::placed();
  GUI::set(document, IDS::PROGRAMS, GUI::Rows{rows.size()});
  GUI::set(
    document, IDS::PROGRAMS,
    GUI::Cursor{at < rows.size() ? at : GUI::Cursor::NONE});
}

void LAUNCHER::ADVANCED::choose(Whole at) {
  if (at >= rows.size() || chosen == rows[at].directory) return;
  chosen = rows[at].directory;
  noted.clear();
  MENU::fold();
}

void LAUNCHER::ADVANCED::enter(const String &leaf) {
  const Whole at = STORE::GET::listed(leaf);
  if (at < STORE::offers.size()) chosen = STORE::GET::placed(STORE::offers[at]);
  settle();
}

void LAUNCHER::ADVANCED::leave() { MENU::fold(); }

auto LAUNCHER::ADVANCED::click(const String &id) -> Flag {
  noted.clear();
  return pressed(CLICKS, id) || pressed(BANKS, id);
}

void LAUNCHER::ADVANCED::land(const String &id) {
  if (id != IDS::PROGRAMS) return;
  if (MENU::stands() && !GUI::GET::pressed(document)) return mark();
  choose(GUI::GET::cursor(document, IDS::PROGRAMS));
}

void LAUNCHER::ADVANCED::take(const String &id) {
  if (id == IDS::PROGRAMS) CORES::launch();
}

auto LAUNCHER::ADVANCED::key(const INPUT::KEYS::Event &event) -> Flag {
  if (!LAUNCHER::GET::struck(event, INPUT::KEYS::ESCAPE) || !MENU::stands())
    return false;
  MENU::fold();
  return true;
}
