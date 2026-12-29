// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/splash/splash.hpp>

#include "../cartridge.hpp"
#include "keys.internal.hpp"

namespace LAUNCHER::KEYS::RING {
namespace {
GUI::Handle chrome = GUI::NONE;
String reached;
}  // namespace
}  // namespace LAUNCHER::KEYS::RING

auto LAUNCHER::KEYS::RING::window() -> GUI::Handle { return chrome; }

void LAUNCHER::KEYS::RING::seek() {
  const Flag here = chrome != GUI::NONE && PAGES::GET::listening() == chrome;
  const GUI::Handle now = SPLASH::ring(here);
  if (here && now != chrome) {
    GUI::edit(now, reached.c_str(), false);
    PAGES::listen(now);
  }
  chrome = now;
  reached = held(chrome);
}

void LAUNCHER::KEYS::RING::open(GUI::Handle document) {
  if (document == chrome)
    SPLASH::ring(true);
  else
    GUI::ring(document, NOTHING, true);
}
