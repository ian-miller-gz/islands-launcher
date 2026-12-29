// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "cards.internal.hpp"

namespace LAUNCHER::CARDS {
namespace {
constexpr STRING::Hot NOTHING = "";

String up;
Float closed = -REST;
GUI::Handle beneath = GUI::NONE;
String reached;

auto held() -> Flag {
  return !up.empty() || CLOCK::GET::elapsed() - closed < REST;
}

auto escape(const INPUT::KEYS::Event &event) -> Flag {
  return event.action == INPUT::KEYS::TEXT &&
         event.codepoint == INPUT::KEYS::ESCAPE;
}

}  // namespace
}  // namespace LAUNCHER::CARDS

auto LAUNCHER::CARDS::show(STRING::Hot card, Flag on) -> Status {
  if (!on) return up == card ? drop(), 0 : 0;
  if (GET::standing() || PAGES::GET::veiled()) return 1;
  up = card;
  beneath = PAGES::GET::document();
  reached = String(GUI::GET::editing(beneath));
  GUI::edit(document, NOTHING);
  PAGES::listen(document);
  return 0;
}

void LAUNCHER::CARDS::drop() {
  if (up.empty()) return;
  up.clear();
  closed = CLOCK::GET::elapsed();
  GUI::edit(document, NOTHING);
  if (!reached.empty()) GUI::edit(beneath, reached.c_str(), false);
}

auto LAUNCHER::CARDS::click(const String &id) -> Flag {
  return QUESTIONS::click(id);
}

auto LAUNCHER::CARDS::key(const INPUT::KEYS::Event &event) -> Flag {
  if (!held() || PAGES::GET::veiled()) return false;
  if (escape(event)) drop();
  return true;
}

void LAUNCHER::CARDS::react() {
  Vector<String> ids;
  for (const GUI::Event &event : GUI::GET::events(document))
    if (event.kind == GUI::Event::CLICKED) ids.push_back(String(event.id));
  for (const String &id : ids) click(id);
}

void LAUNCHER::CARDS::refresh() {
  QUESTIONS::refresh();
  LAUNCHER::show(document, IDS::GROUND, held() && !PAGES::GET::veiled());
  write(up);
  MENU::refresh();
  if (held() || MENU::GET::open()) return;
  if (PAGES::GET::listening() == document) PAGES::listen(GUI::NONE);
}

void LAUNCHER::CARDS::flush(GFX::Pass &pass) { GUI::flush(document, pass); }

auto LAUNCHER::CARDS::GET::standing() -> Flag { return !up.empty(); }

auto LAUNCHER::CARDS::GET::card() -> const String & { return up; }
