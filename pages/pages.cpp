// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "pages.internal.hpp"

namespace LAUNCHER::PAGES {
namespace {
const Page *current = nullptr;
String given, last;
Flag covered = false;

struct Act {
  GUI::Event::Kind kind;
  String id;
};

auto acts(GUI::Handle document) -> Vector<Act> {
  Vector<Act> found;
  for (const GUI::Event &event : GUI::GET::events(document))
    found.push_back({event.kind, String(event.id)});
  return found;
}

void turn(const Page &next) {
  const Page *left = &next == current ? nullptr : current;
  current = &next;
  if (left && left->leave) left->leave();
  if (next.settle) next.settle();
}

void tell(const Page &page, const Act &act) {
  if (act.kind == GUI::Event::CLICKED && page.click) page.click(act.id);
  if (act.kind == GUI::Event::SELECTED && page.land) page.land(act.id);
  if (act.kind == GUI::Event::ACTIVATED && page.take) page.take(act.id);
  if (act.kind == GUI::Event::COMMITTED && page.commit) page.commit(act.id);
}
}  // namespace
}  // namespace LAUNCHER::PAGES

void LAUNCHER::PAGES::start() {
  const Flag bare = entries.empty() && !EDITION::GET::limited();
  const Page *last = GET::page(bare ? String(STORE) : KEPT::GET::held(KEY));
  turn(last == nullptr ? *GET::page(LIBRARY) : *last);
}

auto LAUNCHER::PAGES::open(STRING::Hot page, const String &subject) -> Status {
  const Page *next = GET::page(page);
  if (next == nullptr) return 1;
  if (next == current && subject.empty()) return 0;
  given = last = subject;
  turn(*next);
  KEPT::set(KEY, next->name);
  return 0;
}

void LAUNCHER::PAGES::veil(Flag on) { covered = on; }

void LAUNCHER::PAGES::react() {
  for (const Act &act : acts(RAIL::document))
    if (act.kind == GUI::Event::CLICKED) RAIL::click(act.id);
  const Page &page = *current;
  for (const Act &act : acts(*page.document)) tell(page, act);
  keys();
}

void LAUNCHER::PAGES::refresh() {
  RAIL::refresh();
  for (const Page &page : GET::pages())
    GUI::set(
      *page.document, ROOT, GUI::Visibility{&page == current && !covered});
  if (current->refresh) current->refresh();
  TIPS::refresh();
  CARDS::refresh();
  KEYS::refresh();
}

auto LAUNCHER::PAGES::handed() -> const String & { return last; }

auto LAUNCHER::PAGES::GET::shown() -> STRING::Hot {
  return current == nullptr ? "" : current->name;
}

auto LAUNCHER::PAGES::GET::document() -> GUI::Handle {
  return current == nullptr ? GUI::NONE : *current->document;
}

auto LAUNCHER::PAGES::GET::veiled() -> Flag { return covered; }

auto LAUNCHER::PAGES::GET::subject() -> String {
  return std::exchange(given, String());
}
