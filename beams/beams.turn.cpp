// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/splash/splash.hpp>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot NOTHING = "";

Flag shown = false;
GUI::Handle beneath = GUI::NONE;
String reached;

void open() {
  beneath = PAGES::GET::document();
  reached = String(GUI::GET::editing(beneath));
  GUI::edit(document, NOTHING);
  PAGES::listen(document);
}

void leave() {
  GUI::edit(document, NOTHING);
  PAGES::listen(GUI::NONE);
  if (!reached.empty()) GUI::edit(beneath, reached.c_str(), false);
}
}  // namespace
}  // namespace LAUNCHER::BEAMS

void LAUNCHER::BEAMS::turn(Flag on) {
  if (shown == on) return;
  shown = on;
  PAGES::veil(on);
  SPLASH::show(!on);
  on ? open() : leave();
}

auto LAUNCHER::BEAMS::GET::open() -> Flag { return shown; }
