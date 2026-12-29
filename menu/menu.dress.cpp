// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "menu.internal.hpp"

void LAUNCHER::MENU::PLATE::hide() {
  GUI::edit(CARDS::document, "");
  show(CARDS::document, IDS::GROUND, false);
  show(CARDS::document, IDS::PLATE, false);
}

auto LAUNCHER::MENU::PLATE::window() -> GUI::Extent {
  return GUI::GET::measured(PAGES::GET::document(), PAGES::ROOT);
}

void LAUNCHER::MENU::PLATE::dress(const Vector<Act> &acts) {
  const GUI::Handle document = CARDS::document;
  const Whole marked = GUI::GET::cursor(document, IDS::ACTS);
  const String under(GUI::GET::hover(document));
  for (Whole at = 0; at < acts.size(); at += 1) {
    const String id = item(IDS::ACTS, at);
    const Flag lit = at == marked || id == under;
    const STRING::Hot still = lit ? STYLES::SECOND : STYLES::MUTED;
    const Flag live = acts[at].bar.empty();
    GUI::set(
      document, (id + IDS::CELL::TEXT).c_str(),
      GUI::Style{live ? STYLES::INK : still});
    GUI::set(document, (id + IDS::CELL::BAR).c_str(), GUI::Style{still});
  }
}
