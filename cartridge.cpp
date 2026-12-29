// SPDX-License-Identifier: AGPL-3.0-or-later
#include "cartridge.hpp"

static auto initialize(STRING::Hot assets) -> Status {
  LAUNCHER::EDITION::read();
  LAUNCHER::KEPT::read();
  LAUNCHER::SHADE::read(assets);
  LAUNCHER::TEXT::open(assets);
  if (LAUNCHER::PAGES::mount(assets) != 0) return 1;
  LAUNCHER::SOURCES::read();
  LAUNCHER::LINE::read();
  if (!LAUNCHER::EDITION::GET::limited()) LAUNCHER::KNOWN::read();
  LAUNCHER::location = LAUNCHER::STORE::GET::home();
  LAUNCHER::IDLE::create();
  LAUNCHER::INK::create();
  LAUNCHER::PICTURES::create();
  LAUNCHER::BACK::settle();
  LAUNCHER::MARK::read(assets);
  if (LAUNCHER::BEAMS::mount(assets) != 0) return 1;
  LAUNCHER::scan();
  if (!LAUNCHER::EDITION::GET::limited()) LAUNCHER::QUEUE::read();
  LAUNCHER::RUNS::succeed();
  LAUNCHER::PAGES::start();
  if (!LAUNCHER::EDITION::GET::limited()) LAUNCHER::STORE::argued();
  if (
    !LAUNCHER::EDITION::GET::limited() &&
    LAUNCHER::KEPT::GET::on(LAUNCHER::SETTINGS::CHECK))
    LAUNCHER::KNOWN::refresh(false);
  return 0;
}

static void close() {
  LAUNCHER::QUEUE::close();
  LAUNCHER::STORE::close();
  LAUNCHER::WIRE::close();
  LAUNCHER::LINE::close();
  LAUNCHER::DESKTOP::close();
  LAUNCHER::KEPT::flush();
}

static const CARTRIDGE::Interface interface = {
  .version = CARTRIDGE::VERSION,
  .manifest = "cartridges/.core/launcher/manifest.yaml",
  .initialize = initialize,
  .frame = LAUNCHER::update,
  .close = close,
  .commands = LAUNCHER::COMMANDS::table};

extern "C" auto cartridge() -> const CARTRIDGE::Interface& { return interface; }
