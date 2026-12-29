// SPDX-License-Identifier: AGPL-3.0-or-later

#include "../cartridge.hpp"
#include "keys.internal.hpp"

namespace LAUNCHER::KEYS::RING {
namespace {
Map<GUI::Handle, Mark> marks;
GUI::Handle before = GUI::NONE;
String program;

void turn(GUI::Handle page) {
  if (before == page) return;
  if (before != GUI::NONE) release(before);
  marks.erase(before);
  marks.erase(page);
  forget();
  before = page;
  program = chosen;
}

void keep(GUI::Handle document) {
  const Mark &last = mark(document);
  const Flag anew = last.generation != GUI::GET::generation(document);
  if (anew && !last.reached.empty())
    GUI::edit(document, last.reached.c_str(), false);
}

void lose(GUI::Handle page) {
  if (program == chosen) return;
  program = chosen;
  if (page == LIBRARY::document && held(page) != LIBRARY::IDS::TREE)
    release(page);
}

void state(GUI::Handle shown) {
  const String fence = fenced();
  for (const PAGES::Page &page : PAGES::GET::pages()) {
    const Flag here = *page.document == shown;
    GUI::ring(
      *page.document, here ? fence.c_str() : NOTHING, here && fence.empty());
  }
  GUI::ring(RAIL::document, NOTHING, PAGES::GET::listening() == RAIL::document);
  const String card = CARDS::GET::card();
  const Flag menu = MENU::GET::open();
  GUI::ring(CARDS::document, menu ? MENU::IDS::PLATE : card.c_str(), false);
}

void note(GUI::Handle document) {
  mark(document) = {
    .generation = GUI::GET::generation(document), .reached = held(document)};
}
}  // namespace
}  // namespace LAUNCHER::KEYS::RING

auto LAUNCHER::KEYS::RING::mark(GUI::Handle document) -> Mark & {
  return marks[document];
}

void LAUNCHER::KEYS::refresh() {
  const GUI::Handle page = PAGES::GET::document();
  RING::turn(page);
  RING::seek();
  RING::keep(RAIL::document);
  RING::keep(page);
  RING::lose(page);
  RING::yield(page);
  const GUI::Handle side = GET::aside();
  if (side != GUI::NONE && held(side).empty()) PAGES::listen(GUI::NONE);
  RING::rise(page);
  RING::state(page);
  RING::settle(page);
  RING::note(RAIL::document);
  RING::note(page);
}
