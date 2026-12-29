// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "store.menu.internal.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot SEEK = "menu.library", LACKING = "menu.absent";
constexpr STRING::Hot TUNE = "menu.settings";
constexpr STRING::Hot AGAIN = "known.again", LEAVE = "uninstall.offer";

auto stands(const String &leaf) -> Flag {
  const Whole row = GET::listed(leaf);
  return row < offers.size() && offers[row].installed;
}

void tune(const String &) { PAGES::open(PAGES::SETTINGS); }

void seeking(const String &leaf, Vector<MENU::Act> &acts) {
  if (leaf == LINE::ITEM)
    return acts.push_back({.text = TEXT::get(TUNE), .run = tune});
  acts.push_back(
    {.text = TEXT::get(SEEK),
     .bar = stands(leaf) ? String() : TEXT::get(LACKING),
     .run = [](const String &subject) {
       if (stands(subject)) PAGES::open(PAGES::LIBRARY, subject);
     }});
}

void asking(const String &leaf, Vector<MENU::Act> &acts) {
  acts.push_back(
    {.text = TEXT::get(AGAIN),
     .bar = TEXT::shown(KNOWN::GET::barred(leaf)),
     .run = [](const String &subject) {
       if (KNOWN::GET::barred(subject).empty()) LINE::ask(subject);
     }});
}

void leaving(const String &leaf, Vector<MENU::Act> &acts) {
  if (!stands(leaf)) return;
  const String directory = GET::placed(offers[GET::listed(leaf)]);
  acts.push_back(
    {.text = TEXT::get(LEAVE),
     .bar = UNINSTALL::GET::told(directory),
     .parted = true,
     .run = [](const String &subject) { remove(GET::listed(subject)); }});
}

using Writer = void (*)(const String &leaf, Vector<MENU::Act> &acts);
constexpr Writer WRITERS[] = {OFFER::dealing, seeking, asking, leaving};

auto subject(const String &node) -> String {
  for (Whole at = 0; at < SEATS::ROWS; at += 1)
    if (node == cell(IDS::ROW, at)) return GET::seated(at);
  return {};
}

auto held() -> String { return {}; }

auto name(const String &leaf) -> String {
  for (Whole at = 0; at < GET::rows(); at += 1)
    if (GET::leaf(at) == leaf) return LAUNCHER::GET::plain(GET::cells(at).name);
  return {};
}

auto acts(const String &leaf) -> Vector<MENU::Act> {
  Vector<MENU::Act> found;
  for (const Writer writer : WRITERS) writer(leaf, found);
  return found;
}
}  // namespace

constinit const MENU::Source OFFERS = {
  .page = PAGES::STORE,
  .subject = subject,
  .held = held,
  .name = name,
  .acts = acts};
}  // namespace LAUNCHER::STORE
