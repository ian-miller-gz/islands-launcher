// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY {
namespace {
void launch() {
  const Whole at = LAUNCHER::GET::picked();
  if (at < entries.size()) start(entries[at]);
}

constexpr Click CLICKS[] = {
  {IDS::LAUNCH, launch},
  {IDS::PUPDATE, UPDATE::run},
  {IDS::BACK, RETURN::run},
  {IDS::UNINSTALL, REMOVAL::run},
  {IDS::SHOP, [] { PAGES::open(PAGES::STORE); }}};

constexpr Bank BANKS[] = {
  {IDS::RUNFIRST, ROWS, STRIP::log},
  {IDS::RUNSECOND, ROWS, STRIP::act},
  {IDS::RUNCLEAR, ROWS, STRIP::clear}};

constexpr TEXT::Label LABELS[] = {
  {IDS::PUPDATE, "library.renew"},
  {IDS::UNINSTALL, "uninstall.offer"},
  {IDS::EMPTYLINE, "library.empty"},
  {IDS::SHOP, "library.shop"}};

Whole folded = 0;

void fold(Whole at) {
  const Whole now = GUI::GET::polls();
  if (folded == now) return;
  folded = now;
  toggle(at);
}

auto unfold(const String &id) -> Flag {
  const Whole at = LISTING::entry(id);
  if (at >= entries.size()) return false;
  if (!entries[at].bundle) fold(at);
  return true;
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY

void LAUNCHER::LIBRARY::settle() {
  const String subject = PAGES::GET::subject();
  if (subject.empty()) return;
  for (Whole at = 0; at < entries.size(); at += 1) {
    if (LAUNCHER::GET::leaf(entries[at].directory) != subject) continue;
    choose(at);
    return mark();
  }
}

void LAUNCHER::LIBRARY::refresh() {
  TEXT::lay(document, LABELS);
  show(document, IDS::EMPTY, entries.empty());
  show(document, IDS::SHOP, !EDITION::GET::limited());
  show(document, IDS::PROGRAMS, !entries.empty());
  LISTING::refresh();
  LINEWORK::refresh();
  PANEL::refresh();
}

auto LAUNCHER::LIBRARY::click(const String &id) -> Flag {
  return pressed(CLICKS, id) || pressed(BANKS, id) || unfold(id);
}

void LAUNCHER::LIBRARY::land(const String &id) {
  if (id == IDS::TREE) choose(GUI::GET::cursor(document, IDS::TREE));
}

void LAUNCHER::LIBRARY::take(const String &id) {
  const Whole at = GUI::GET::cursor(document, id.c_str());
  if (id != IDS::TREE || at >= entries.size()) return;
  const Entry &entry = entries[at];
  if (!entry.bundle) return fold(at);
  if (RUNS::GET::count(entry.directory) == 0) start(entry);
}
