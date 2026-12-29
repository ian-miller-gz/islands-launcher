// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"

namespace LAUNCHER::LIBRARY::UPDATE {
namespace {
namespace STORE = LAUNCHER::STORE;

auto begins(const STORE::Verdict &verdict) -> Flag {
  return verdict.live && (verdict.act == STORE::Act::UPDATE ||
                          verdict.act == STORE::Act::RETRY);
}

auto stood(const String &leaf) -> STORE::Verdict {
  const Flag open = !EDITION::GET::limited() && !leaf.empty();
  return open ? STORE::GET::verdict(leaf) : STORE::Verdict{};
}

auto newest(const String &leaf) -> String {
  const Whole row = STORE::GET::listed(leaf);
  return row < STORE::offers.size() ? STORE::GET::version(STORE::offers[row])
                                    : String();
}

void say(const Entry &entry, const String &text, STRING::Hot style) {
  const Float room = GET::room().width - SIDE * 2 - REMOVAL::reach(entry);
  show(document, IDS::PSTATE, !text.empty());
  GUI::set(document, IDS::PSTATE, GUI::Style{style});
  GUI::set(
    document, IDS::PSTATE,
    GUI::Text{LAUNCHER::GET::fitted(document, IDS::PSTATE, text, room)});
}

void gauge(const String &leaf) {
  const Float share = QUEUE::GET::share(leaf);
  show(document, IDS::PPROGRESS, share >= 0);
  if (share >= 0) GUI::set(document, IDS::PPROGRESS, GUI::Fraction{share});
}

void rest(const Entry &entry, const STORE::Verdict &verdict) {
  const String barred = GET::barred(entry);
  if (!barred.empty()) return say(entry, TEXT::get(barred), STYLES::MUTED);
  const String kept = RETURN::told(entry);
  if (kept.empty() && verdict.act == STORE::Act::UPDATE)
    return say(entry, verdict.text, verdict.style);
  say(entry, kept, STYLES::MUTED);
}
}  // namespace
}  // namespace LAUNCHER::LIBRARY::UPDATE

auto LAUNCHER::LIBRARY::UPDATE::told(const Entry &entry) -> String {
  const String leaf = LAUNCHER::GET::leaf(entry.directory);
  return QUEUE::GET::underway(leaf) ? QUEUE::GET::told(leaf) : offered(entry);
}

auto LAUNCHER::LIBRARY::UPDATE::offered(const Entry &entry) -> String {
  constexpr STRING::Hot NEWER = "library.update";
  const String leaf = LAUNCHER::GET::leaf(entry.directory);
  if (EDITION::GET::limited() || !STORE::GET::update(leaf)) return {};
  return TEXT::fill(NEWER, newest(leaf));
}

void LAUNCHER::LIBRARY::UPDATE::refresh(const Entry &entry) {
  const String leaf = LAUNCHER::GET::leaf(entry.directory);
  const STORE::Verdict verdict = stood(leaf);
  show(document, IDS::PUPDATE, STORE::GET::update(leaf) && begins(verdict));
  gauge(leaf);
  if (verdict.act == STORE::Act::CANCEL)
    return say(entry, verdict.text, verdict.style);
  for (const String &told :
       {BACK::GET::refused(entry.directory),
        UNINSTALL::GET::refused(entry.directory)})
    if (!told.empty()) return say(entry, told, STYLES::FAULT);
  if (verdict.act == STORE::Act::RETRY)
    return say(entry, verdict.text, verdict.style);
  rest(entry, verdict);
}

void LAUNCHER::LIBRARY::UPDATE::run() {
  QUEUE::add(LAUNCHER::GET::leaf(chosen));
}
