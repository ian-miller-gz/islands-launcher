// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace LAUNCHER::LINE {
namespace {
auto begun() -> const QUEUE::Item * {
  const QUEUE::Item *item = QUEUE::GET::item(ITEM);
  if (item == nullptr || item->state != QUEUE::State::WORKING) return nullptr;
  return item;
}
}  // namespace
}  // namespace LAUNCHER::LINE

void LAUNCHER::LINE::resume() {
  const QUEUE::Item *item = begun();
  if (item == nullptr || STORE::GET::newer(item->version, GET::held())) return;
  resumed = true;
  QUEUE::finish(ITEM);
  INSTALLER::clear({INSTALLER::folder()});
}

void LAUNCHER::LINE::rejoin() {
  resume();
  if (begun() == nullptr) return;
  if (!INSTALLER::works())
    return STORE::fail(
      offer, STORE::FAULT::ISLANDS, {INSTALLER::report().last});
  INSTALLER::job = {.begun = true, .joined = true};
  STORE::run(offer, GET::joined());
}

void LAUNCHER::LINE::settle() {
  if (INSTALLER::job.settled && offer.fault.empty()) {
    wanted.clear();
    KNOWN::keep();
  }
  if (INSTALLER::job.size) INSTALLER::job.size->watch.stopped = true;
  if (INSTALLER::job.begun || !offer.fault.empty())
    INSTALLER::clear({INSTALLER::folder()});
  INSTALLER::job = {};
}

auto LAUNCHER::LINE::stop() -> Flag {
  if (INSTALLER::job.begun && !INSTALLER::stop()) return false;
  INSTALLER::quit();
  settle();
  return true;
}

auto LAUNCHER::LINE::GET::resumed() -> Flag { return LINE::resumed; }

auto LAUNCHER::LINE::GET::begun() -> Flag { return INSTALLER::job.begun; }

auto LAUNCHER::LINE::GET::stoppable() -> Flag {
  return INSTALLER::job.report.ready.empty() && !INSTALLER::job.settled;
}
