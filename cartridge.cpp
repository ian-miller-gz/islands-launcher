// SPDX-License-Identifier: AGPL-3.0-or-later
#include "cartridge.hpp"

static auto initialize(STRING::Hot assets) -> Status {
  LAUNCHER::EDITION::read();
  LAUNCHER::SHADE::read(assets);
  LAUNCHER::document = GUI::mount(assets, LAUNCHER::LAYOUT);
  if (LAUNCHER::document == GUI::NONE) return 1;
  LAUNCHER::SOURCES::read();
  LAUNCHER::LINE::read();
  LAUNCHER::location = LAUNCHER::STORE::GET::home();
  LAUNCHER::IDLE::create();
  LAUNCHER::scan();
  if (!LAUNCHER::EDITION::GET::limited()) LAUNCHER::STORE::argued();
  LAUNCHER::notice();
  LAUNCHER::WATCH::attach();
  if (!LAUNCHER::EDITION::GET::limited()) LAUNCHER::LINE::check();
  return 0;
}

static void close() {
  LAUNCHER::STORE::close();
  LAUNCHER::stop();
  LAUNCHER::WATCH::detach();
}

static const CARTRIDGE::Interface interface = {
  .version = CARTRIDGE::VERSION,
  .manifest = "cartridges/.core/launcher/manifest.yaml",
  .initialize = initialize,
  .frame = LAUNCHER::update,
  .close = close};

extern "C" auto cartridge() -> const CARTRIDGE::Interface& { return interface; }
