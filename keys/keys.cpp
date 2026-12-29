// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../cartridge.hpp"
#include "keys.internal.hpp"

namespace LAUNCHER::KEYS {
namespace {
using Key = INPUT::KEYS::Event;

auto typed(const Key &event, Whole code) -> Flag {
  return event.action == INPUT::KEYS::TEXT && event.codepoint == code;
}

auto enter(GUI::Handle document, const Key &event) -> Flag {
  if (document == GUI::NONE) return false;
  RING::open(document);
  PAGES::listen(document == PAGES::GET::document() ? GUI::NONE : document);
  GUI::key(document, event);
  GUI::GET::keyed(document);
  return !held(document).empty();
}

auto cross(GUI::Handle document, const Key &event) -> Flag {
  if (!typed(event, INPUT::KEYS::TAB)) return false;
  if (!fenced().empty()) return true;
  const GUI::Handle order[] = {
    PAGES::GET::document(), RAIL::document, RING::window()};
  constexpr Whole COUNT = std::size(order);
  Whole at = std::ranges::find(order, document) - order;
  release(document);
  for (Whole tried = 0; tried < COUNT; tried += 1) {
    at = (at + (event.shift ? COUNT - 1 : 1)) % COUNT;
    if (enter(order[at], event)) break;
  }
  return true;
}

auto turn(GUI::Handle, const Key &event) -> Flag {
  if (!event.control || event.shift || event.alt) return false;
  const auto door = std::ranges::find_if(
    DOORS, [&](const Door &each) { return typed(event, each.code); });
  if (door == std::end(DOORS)) return false;
  if (!fenced().empty() || PAGES::GET::page(door->page) == nullptr) return true;
  if (String(door->page) == PAGES::GET::shown()) return true;
  release(RAIL::document);
  release(RING::window());
  PAGES::listen(GUI::NONE);
  PAGES::open(door->page);
  return true;
}

auto step(GUI::Handle document, const Key &event) -> Flag {
  const Flag up = event.action == INPUT::KEYS::UP;
  if (document != RAIL::document || (!up && event.action != INPUT::KEYS::DOWN))
    return false;
  Vector<String> shown;
  for (const PAGES::Page &page : PAGES::GET::pages())
    if (PAGES::GET::page(page.name) != nullptr) shown.push_back(page.name);
  if (up) std::ranges::reverse(shown);
  const auto at = std::ranges::find(shown, held(document));
  if (at == shown.end() || std::next(at) == shown.end()) return true;
  GUI::edit(document, std::next(at)->c_str(), false);
  return true;
}

auto close(GUI::Handle, const Key &event) -> Flag {
  if (!typed(event, INPUT::KEYS::ESCAPE) || fenced().empty()) return false;
  const PAGES::Page *page = PAGES::GET::page(PAGES::GET::shown());
  if (page->key != nullptr && page->key(event)) return true;
  if (page->leave != nullptr) page->leave();
  return true;
}

using Taker = auto (*)(GUI::Handle document, const Key &event) -> Flag;
constexpr Taker TAKERS[] = {cross, turn, step, close};
}  // namespace
}  // namespace LAUNCHER::KEYS

auto LAUNCHER::KEYS::take(GUI::Handle document, const INPUT::KEYS::Event &event)
  -> Flag {
  const Flag ours = document == PAGES::GET::document() || beside(document);
  if (PAGES::GET::veiled() || !ours) return false;
  return std::ranges::any_of(
    TAKERS, [&](Taker taker) { return taker(document, event); });
}
