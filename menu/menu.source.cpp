// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/gui/roster.hpp>
#include <iterator>

#include "../cartridge.hpp"
#include "menu.internal.hpp"

namespace LAUNCHER::MENU {
namespace {
constexpr Whole SUMMONS = 10;

const Source *const SOURCES[] = {
  &LIBRARY::OFFERS, &STORE::OFFERS, &LOGS::OFFERS};

auto summoned(const INPUT::KEYS::Event &event) -> Flag {
  if (event.action == INPUT::KEYS::MENU) return true;
  return event.action == INPUT::KEYS::HOTKEY && event.shift &&
         event.codepoint == SUMMONS;
}

auto typed(const INPUT::KEYS::Event &event, Whole code) -> Flag {
  return event.action == INPUT::KEYS::TEXT && event.codepoint == code;
}

auto reached(const Source &source) -> String {
  const GUI::Handle page = PAGES::GET::document();
  const String node(GUI::GET::editing(page));
  const Flag list = GUI::GET::entry(page, node.c_str()).kind == "list";
  return list || GET::owner(source, node).empty() ? source.held() : node;
}

auto summon() -> Flag {
  const Source *source = GET::source();
  const String node = source ? reached(*source) : String();
  if (node.empty()) return false;
  const GUI::Entry entry =
    GUI::GET::entry(PAGES::GET::document(), node.c_str());
  return raise(node, {.at = entry.origin, .held = entry.measured}, true);
}
}  // namespace
}  // namespace LAUNCHER::MENU

auto LAUNCHER::MENU::GET::source() -> const Source * {
  if (CARDS::GET::standing() || PAGES::GET::veiled()) return nullptr;
  const auto at = std::ranges::find_if(SOURCES, [](const Source *source) {
    return PAGES::GET::shown() == String(source->page);
  });
  return at == std::end(SOURCES) ? nullptr : *at;
}

auto LAUNCHER::MENU::GET::owner(const Source &source, const String &node)
  -> String {
  const GUI::Handle page = PAGES::GET::document();
  for (String at = node; !at.empty();
       at = String(GUI::GET::entry(page, at.c_str()).parent))
    if (const String subject = source.subject(at); !subject.empty())
      return subject;
  return {};
}

auto LAUNCHER::MENU::key(const INPUT::KEYS::Event &event) -> Flag {
  if (!GET::open()) return summoned(event) && summon();
  if (summoned(event) || typed(event, INPUT::KEYS::ESCAPE)) close();
  if (typed(event, ' ')) take(IDS::ACTS);
  return true;
}
