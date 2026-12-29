// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot RISK = "settings.release.note";
constexpr STRING::Hot OWN = "settings.release.source";

auto following() -> Flag {
  return STORE::GET::running() && STORE::GET::walking(GET::steps());
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::own() -> String {
  const auto manifest = CARTRIDGE::MANIFEST::read(SEAT);
  const auto found = manifest.keys.find(KEY);
  return found == manifest.keys.end() ? String() : found->second;
}

auto LAUNCHER::LINE::GET::barred() -> String {
  if (renewing() || QUEUE::GET::underway(ITEM)) return TEXT::BARRED::ISLANDS;
  if (STORE::GET::running() && cloned()) return TEXT::BARRED::BUSY;
  return {};
}

auto LAUNCHER::LINE::GET::barred(const String &leaf) -> String {
  if (itself(leaf)) return barred();
  const Whole row = STORE::GET::listed(leaf);
  const Flag works =
    row < STORE::offers.size() && STORE::GET::working(STORE::offers[row]);
  return works ? TEXT::BARRED::BUSY : String();
}

auto LAUNCHER::LINE::GET::note() -> String {
  if (following()) return TEXT::shown(STORE::GET::step());
  if (const String reason = barred(); !reason.empty()) return TEXT::get(reason);
  if (!offer.fault.empty() && cloned()) return TEXT::shown(offer.fault);
  if (placed(followed) == ISLANDS::SELECT::NONE)
    return TEXT::fill(OWN, followed);
  return TEXT::get(RISK);
}

void LAUNCHER::LINE::ask(const String &leaf) {
  if (leaf.empty()) return KNOWN::refresh(true);
  if (leaf == ITEM) return check();
  const Whole row = STORE::GET::listed(leaf);
  if (row < STORE::offers.size() && STORE::offers[row].reaching)
    STORE::desist();
  KNOWN::ask(leaf);
}

void LAUNCHER::LINE::take(const String &leaf, const String &line) {
  if (!GET::barred(leaf).empty()) return;
  if (GET::itself(leaf)) return pick(line.empty() ? STABLE : line);
  set(leaf, line);
  ask(leaf);
}

void LAUNCHER::LINE::pick(const String &line) {
  if (!SOURCES::GET::taken(LAUNCHER, line) || !GET::barred().empty()) return;
  const Flag same = line == followed && offer.fault.empty();
  followed = line;
  write();
  KEPT::set(KEY, line);
  if (same) return;
  wanted.clear();
  if (STORE::GET::reaching()) STORE::desist();
  ask({});
  follow();
}
