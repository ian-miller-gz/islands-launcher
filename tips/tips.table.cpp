// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "tips.internal.hpp"

namespace LAUNCHER::TIPS {
namespace {
constexpr Tip TABLE[] = {
  {SIDE, PAGES::LIBRARY, "tip.library"},
  {SIDE, PAGES::STORE, "tip.store"},
  {SIDE, PAGES::LOGS, nullptr, CHOSEN::logged},
  {SIDE, PAGES::SETTINGS, "tip.settings"},
  {PAGES::LIBRARY, LIBRARY::IDS::LAUNCH, nullptr, CHOSEN::launched,
   CHOSEN::enters},
  {PAGES::LIBRARY, LIBRARY::IDS::PUPDATE, "tip.update"},
  {PAGES::LIBRARY, LIBRARY::IDS::BACK, "tip.back"},
  {PAGES::LIBRARY, LIBRARY::IDS::UNINSTALL, "tip.uninstall"},
  {.page = PAGES::LIBRARY,
   .control = LIBRARY::IDS::RUNFIRST,
   .text = "tip.log",
   .bank = true},
  {.page = PAGES::LIBRARY,
   .control = LIBRARY::IDS::RUNSECOND,
   .chosen = CHOSEN::acted,
   .bank = true},
  {.page = PAGES::LIBRARY,
   .control = LIBRARY::IDS::RUNCLEAR,
   .text = "tip.clear",
   .bank = true},
  {.page = PAGES::STORE,
   .control = STORE::IDS::ACT,
   .chosen = CHOSEN::stored,
   .bank = true},
  {PAGES::STORE, STORE::IDS::AGAIN, "tip.ask"},
  {PAGES::STORE, STORE::IDS::ALL, "tip.all"},
  {.page = PAGES::LOGS,
   .control = LOGS::IDS::TABCLOSE,
   .text = "tip.tab",
   .bank = true},
  {PAGES::LOGS, LOGS::IDS::COPYLOG, "tip.copy"},
  {PAGES::LOGS, LOGS::IDS::OPENFOLDER, "tip.folder"},
  {PAGES::LOGS, LOGS::IDS::FOLLOW, "tip.newest"},
  {PAGES::SETTINGS, SETTINGS::IDS::RETURN::DOOR, "tip.back"},
  {PAGES::SETTINGS, SETTINGS::IDS::LINE, "tip.line"},
  {PAGES::SETTINGS, SETTINGS::IDS::SOURCES, "tip.sources"},
  {PAGES::SETTINGS, SETTINGS::IDS::JOIN, "tip.add"},
  {PAGES::SETTINGS, SETTINGS::IDS::FORGET, "tip.forget"},
  {.page = PAGES::SETTINGS,
   .control = SETTINGS::IDS::SOLID,
   .chosen = CHOSEN::drawn,
   .bank = true},
  {PAGES::SETTINGS, SETTINGS::IDS::SOURCE::SIDE, "tip.side"},
  {PAGES::SETTINGS, SETTINGS::IDS::SOURCE::FIND, "tip.find"},
  {PAGES::SETTINGS, SETTINGS::IDS::SOURCE::CLOSE, "tip.close"}};
}  // namespace
}  // namespace LAUNCHER::TIPS

auto LAUNCHER::TIPS::table() -> std::span<const Tip> { return TABLE; }
