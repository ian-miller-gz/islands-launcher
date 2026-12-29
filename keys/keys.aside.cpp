// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "keys.internal.hpp"

namespace LAUNCHER::KEYS::RING {
namespace {
struct Aside {
  Flag window = false;
  String control;
};

Aside aside;
}  // namespace
}  // namespace LAUNCHER::KEYS::RING

void LAUNCHER::KEYS::RING::yield(GUI::Handle page) {
  if (CARDS::GET::standing()) {
    for (const GUI::Handle each : {RAIL::document, window()}) {
      const String control = held(each);
      if (!control.empty()) aside = {each == window(), control};
      release(each);
    }
    return release(page);
  }
  if (aside.control.empty()) return;
  if (PAGES::GET::listening() == CARDS::document) return;
  const Aside last = std::exchange(aside, {});
  const GUI::Handle document = last.window ? window() : RAIL::document;
  GUI::edit(document, last.control.c_str(), false);
  PAGES::listen(document);
}

auto LAUNCHER::KEYS::beside(GUI::Handle document) -> Flag {
  return document != GUI::NONE &&
         (document == RAIL::document || document == RING::window());
}

auto LAUNCHER::KEYS::GET::aside() -> GUI::Handle {
  const GUI::Handle last = PAGES::GET::listening();
  return beside(last) ? last : GUI::NONE;
}
