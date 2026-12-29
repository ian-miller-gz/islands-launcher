// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
auto alarming(const Tab &tab) -> Flag {
  const Run *run = RUNS::GET::run(tab.process);
  return tab.stage == Stage::FELL && !tab.seen && run != nullptr &&
         !run->cleared;
}
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::side() {
  const Whole count = GET::running();
  PAGES::name(
    PAGES::LOGS, count > 0 ? TEXT::fill("logs.side", count) : String());
  PAGES::ring(PAGES::LOGS, GET::alarmed());
}

auto LAUNCHER::LOGS::GET::running() -> Whole {
  return static_cast<Whole>(std::ranges::count(tabs, false, &Tab::finished));
}

auto LAUNCHER::LOGS::GET::alarmed() -> Flag {
  return std::ranges::any_of(tabs, alarming);
}
