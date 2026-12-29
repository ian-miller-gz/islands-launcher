// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"
#include "library.menu.internal.hpp"

namespace LAUNCHER::LIBRARY {
namespace {
constexpr STRING::Hot LAUNCH = "library.launch", ANOTHER = "library.another";
constexpr STRING::Hot LEAVE = "uninstall.offer", PART = "menu.part";

auto listed(const String &directory) -> const Entry * {
  const auto at = std::ranges::find(entries, directory, &Entry::directory);
  return at == entries.end() || !at->bundle ? nullptr : &*at;
}

void launching(const Entry &entry, Vector<MENU::Act> &acts) {
  const Flag again = RUNS::GET::count(entry.directory) > 0;
  acts.push_back(
    {.text = TEXT::get(again ? ANOTHER : LAUNCH),
     .bar = TEXT::shown(GET::barred(entry)),
     .run = [](const String &subject) {
       if (const Entry *found = listed(subject)) start(*found);
     }});
}

void updating(const Entry &entry, Vector<MENU::Act> &acts) {
  const String text = UPDATE::offered(entry);
  if (text.empty()) return;
  const Flag busy = QUEUE::GET::underway(LAUNCHER::GET::leaf(entry.directory));
  acts.push_back(
    {.text = text,
     .bar = busy ? TEXT::get(TEXT::BARRED::BUSY) : String(),
     .run = [](const String &subject) {
       QUEUE::add(LAUNCHER::GET::leaf(subject));
     }});
}

void returning(const Entry &entry, Vector<MENU::Act> &acts) {
  const String text = BACK::GET::offered(entry.directory);
  if (text.empty()) return;
  acts.push_back({.text = text, .bar = RETURN::told(entry), .run = BACK::ask});
}

void leaving(const Entry &entry, Vector<MENU::Act> &acts) {
  const Flag offered = UNINSTALL::GET::offered(entry.directory);
  acts.push_back(
    {.text = TEXT::get(LEAVE),
     .bar = offered ? REMOVAL::told(entry) : TEXT::get(PART),
     .parted = true,
     .run = UNINSTALL::ask});
}
using Writer = void (*)(const Entry &entry, Vector<MENU::Act> &acts);
constexpr Writer WRITERS[] = {launching,       updating,  OFFER::logging,
                              OFFER::stopping, returning, leaving};

auto subject(const String &node) -> String {
  if (node == IDS::CHOSEN) return chosen;
  const Whole at = LISTING::entry(node);
  if (at >= entries.size() || !entries[at].bundle) return {};
  return entries[at].directory;
}

auto held() -> String {
  if (LAUNCHER::GET::picked() >= entries.size()) return {};
  const String row = LISTING::row();
  return row.empty() ? String(IDS::LAUNCH) : row;
}

auto name(const String &directory) -> String {
  std::error_code slip;
  const Entry *entry = listed(directory);
  const auto file = std::filesystem::path(directory) / MANIFEST;
  if (entry == nullptr || !std::filesystem::exists(file, slip)) return {};
  return LAUNCHER::GET::plain(entry->name);
}

auto acts(const String &directory) -> Vector<MENU::Act> {
  Vector<MENU::Act> found;
  if (const Entry *entry = listed(directory))
    for (const Writer writer : WRITERS) writer(*entry, found);
  return found;
}

void choose(const String &directory) {
  const auto at = std::ranges::find(entries, directory, &Entry::directory);
  LAUNCHER::choose(static_cast<Whole>(at - entries.begin()));
  mark();
}
}  // namespace

constinit const MENU::Source OFFERS = {
  .page = PAGES::LIBRARY,
  .subject = subject,
  .held = held,
  .name = name,
  .acts = acts,
  .choose = choose};
}  // namespace LAUNCHER::LIBRARY
