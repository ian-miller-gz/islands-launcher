// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/gui/roster.hpp>

#include "../cartridge.hpp"
#include "keys.internal.hpp"

namespace LAUNCHER::KEYS {
namespace {
constexpr Fence FENCES[] = {
  {PAGES::SETTINGS, SETTINGS::IDS::LINES},
  {PAGES::SETTINGS, SETTINGS::IDS::SOURCE::CARD}};

String fence, opener;
Flag keyed = false;

auto clicked(GUI::Handle page) -> String {
  String last;
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == GUI::Event::CLICKED) last = event.id;
  return last;
}

auto shown(GUI::Handle page, const String &id) -> Flag {
  return std::ranges::any_of(
    GUI::GET::roster(page),
    [&](const GUI::Entry &entry) { return entry.shown && entry.id == id; });
}
}  // namespace
}  // namespace LAUNCHER::KEYS

auto LAUNCHER::KEYS::fenced() -> String {
  const String page = PAGES::GET::shown();
  for (const Fence &each : FENCES)
    if (
      page == each.page &&
      GUI::GET::visibility(PAGES::GET::document(), each.node))
      return each.node;
  return {};
}

void LAUNCHER::KEYS::RING::forget() { fence.clear(); }

void LAUNCHER::KEYS::RING::rise(GUI::Handle page) {
  const String now = fenced();
  if (now.empty() || now == fence) return;
  opener = clicked(page);
  keyed = !opener.empty() && opener == mark(page).reached;
  if (held(page) == opener) release(page);
}

void LAUNCHER::KEYS::RING::settle(GUI::Handle page) {
  const String now = fenced(), before = fence;
  fence = now;
  if (now == before) return;
  if (!now.empty()) {
    if (keyed && held(page).empty()) GUI::key(page, TAB);
    return;
  }
  const String pressed = clicked(page);
  const Flag hand = pressed != mark(page).reached && shown(page, pressed);
  GUI::edit(page, hand ? pressed.c_str() : opener.c_str(), false);
  if (hand || !keyed) release(page);
}
