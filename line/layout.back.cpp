// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::LINE {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS::RETURN;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot TO = "back.islands", FORTH = "back.islands.forth";
constexpr STRING::Hot OFFLINE = "back.islands.offline";
constexpr STRING::Hot BROKEN = "back.islands.failed";
constexpr Float EDGE = 12, PERIOD = 1;

struct Versions {
  Float read = -PERIOD;
  String former, own;
};

auto versions() -> const Versions & {
  static Versions held;
  const Float now = CLOCK::GET::elapsed();
  if (now - held.read < PERIOD) return held;
  held = {now, GET::before(), GET::recorded(RECORD)};
  return held;
}

auto walking() -> Flag {
  return STORE::GET::running() && STORE::GET::walking(GET::returns());
}

auto failed() -> Flag { return !walking() && !former.fault.empty(); }

auto told() -> String {
  const String step = STORE::GET::step();
  if (failed())
    return TEXT::get(former.fault == STORE::FAULT::NETWORK ? OFFLINE : BROKEN);
  if (walking() && step == RESTING)
    return TEXT::fill(RESTING, RUNS::GET::standing());
  if (walking()) return TEXT::shown(step);
  if (GET::renewing() || QUEUE::GET::underway(ITEM))
    return TEXT::get(TEXT::BARRED::ISLANDS);
  return STORE::GET::running() ? TEXT::get(TEXT::BARRED::BUSY) : String();
}

void widen(const String &text) {
  auto extent = GUI::GET::extent(document, IDS::DOOR);
  extent.w = LAUNCHER::GET::advance(document, IDS::DOOR) *
               static_cast<Float>(text.size()) +
             EDGE * 2;
  GUI::set(document, IDS::DOOR, extent);
}
}  // namespace
}  // namespace LAUNCHER::LINE

void LAUNCHER::LINE::RETURN::refresh() {
  const auto &[read, version, own] = versions();
  show(document, IDS::DOOR, !version.empty());
  show(document, IDS::STATE, !version.empty());
  if (version.empty()) return;
  const Flag again = STORE::GET::newer(version, own);
  const String text = TEXT::fill(again ? FORTH : TO, version);
  GUI::set(document, IDS::DOOR, GUI::Text{text});
  GUI::set(
    document, IDS::DOOR,
    GUI::Style{GET::returnable() ? STYLES::PLACE : STYLES::STILL});
  widen(text);
  GUI::set(document, IDS::STATE, GUI::Text{told()});
  GUI::set(
    document, IDS::STATE, GUI::Style{failed() ? STYLES::FAULT : STYLES::MUTED});
}

auto LAUNCHER::LINE::RETURN::click(const String &id) -> Flag {
  if (id != IDS::DOOR) return false;
  retreat();
  return true;
}
