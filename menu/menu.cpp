// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/gui/nga.hpp>
#include <island/window/backend.hpp>

#include "../cartridge.hpp"
#include "menu.internal.hpp"

namespace LAUNCHER::MENU {
namespace {
struct Standing {
  const Source *source = nullptr;
  String subject;
  Vector<Act> acts;
  GUI::Extent window;
  Whole generation = 0;
  Flag focused = false;
  GUI::Handle back = GUI::NONE;
};

Standing now;

auto stands() -> Flag {
  if (GET::source() != now.source) return false;
  if (now.generation != GUI::GET::generation(CARDS::document)) return false;
  if (now.focused && !WINDOW::GET::focused()) return false;
  if (now.window != PLATE::window()) return false;
  return !now.source->name(now.subject).empty();
}

void hear() {
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(CARDS::document);
  if (ask.asked) click(ask.target);
  String pressed, taken;
  for (const GUI::Event &event : GUI::GET::events(CARDS::document)) {
    if (event.kind == GUI::Event::CLICKED) pressed = event.id;
    if (event.kind == GUI::Event::ACTIVATED) taken = event.id;
  }
  click(pressed);
  take(taken);
}

void ask() {
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(PAGES::GET::document());
  if (ask.asked) raise(ask.target, {.at = {.x = ask.x, .y = ask.y}});
}
}  // namespace
}  // namespace LAUNCHER::MENU

auto LAUNCHER::MENU::raise(
  const String &node, const PLATE::Point &point, Flag marked) -> Flag {
  const Source *source = GET::source();
  const String subject = source ? GET::owner(*source, node) : String();
  if (subject.empty()) return false;
  if (source->choose != nullptr) source->choose(subject);
  now = {
    .source = source,
    .subject = subject,
    .acts = source->acts(subject),
    .window = PLATE::window(),
    .generation = GUI::GET::generation(CARDS::document),
    .focused = WINDOW::GET::focused(),
    .back = KEYS::GET::aside()};
  PLATE::raise(source->name(subject), now.acts, point, marked);
  PAGES::listen(CARDS::document);
  return true;
}

void LAUNCHER::MENU::poll() {
  if (!GET::open()) return ask();
  stands() ? hear() : close();
}

void LAUNCHER::MENU::refresh() {
  if (GET::open()) PLATE::dress(now.acts);
}

auto LAUNCHER::MENU::click(const String &id) -> Flag {
  if (!GET::open() || id != IDS::GROUND) return false;
  return close(), true;
}

void LAUNCHER::MENU::take(const String &id) {
  const Whole at = GUI::GET::cursor(CARDS::document, IDS::ACTS);
  if (id != IDS::ACTS || at >= now.acts.size() || !now.acts[at].bar.empty())
    return;
  const Standing last = now;
  close();
  last.acts[at].run(last.subject);
}

void LAUNCHER::MENU::close() {
  if (!GET::open()) return;
  const GUI::Handle back = now.back;
  now = {};
  PLATE::hide();
  if (!CARDS::GET::standing()) PAGES::listen(back);
}

auto LAUNCHER::MENU::GET::open() -> Flag { return now.source != nullptr; }
