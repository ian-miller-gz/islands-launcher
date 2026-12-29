// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../cartridge.hpp"
#include "beams.internal.hpp"

namespace LAUNCHER::BEAMS {
namespace {
constexpr STRING::Hot STOOD = "beams";

Flag hidden = false;
Flag fresh = true;
Float until = 0;

auto works() -> Flag {
  const QUEUE::Item *item = QUEUE::GET::item(LINE::ITEM);
  const Flag works = item != nullptr && item->state == QUEUE::State::WORKING &&
                     LINE::GET::share() > 0;
  hidden = hidden && works;
  return works;
}

void resume() {
  if (!KEPT::GET::on(STOOD)) return;
  KEPT::drop(STOOD);
  const Float slide = SETTINGS::GET::still() ? 0 : SLIDE;
  if (LINE::GET::resumed())
    until = CLOCK::GET::elapsed() + HOLD + slide + LINGER;
}

auto returns() -> Flag {
  if (std::exchange(fresh, false)) resume();
  return CLOCK::GET::elapsed() < until;
}

auto returned(Float share) -> String {
  return TEXT::get(share < 1 ? LINE::EXCHANGING : LINE::FINISHED);
}

void drop() { until = 0; }
}  // namespace
}  // namespace LAUNCHER::BEAMS

constexpr LAUNCHER::BEAMS::Source LAUNCHER::BEAMS::WORK = {
  .stands = works,
  .ready = [](Float seconds) { return !hidden && seconds >= PATIENCE; },
  .share = [](Float) { return LINE::GET::share(); },
  .step = [](Float) { return QUEUE::GET::told(LINE::ITEM); },
  .late = [](Float) { return !QUEUE::GET::stoppable(LINE::ITEM); },
  .cancel = [] { QUEUE::cancel(LINE::ITEM); },
  .hide = [] { hidden = true; }};

constexpr LAUNCHER::BEAMS::Source LAUNCHER::BEAMS::RETURN = {
  .stands = returns,
  .ready = [](Float) { return true; },
  .share = [](Float seconds) { return seconds < HOLD ? LINE::SWAP : 1.0f; },
  .step = returned,
  .late = [](Float) { return true; },
  .cancel = drop,
  .hide = drop,
  .brief = true};

void LAUNCHER::BEAMS::keep() {
  if (GET::open()) KEPT::set(STOOD, KEPT::ON);
}
