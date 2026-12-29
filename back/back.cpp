// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "back.internal.hpp"

namespace LAUNCHER::BACK {
namespace {
constexpr STRING::Hot TO = "back.to", FORTH = "back.forth";
constexpr STRING::Hot HELD = "back.refused", DENIED = "back.denied";

auto returning(const String &directory, const String &version) -> Flag {
  return GET::left(LAUNCHER::GET::leaf(directory)) == version;
}

auto runs(const String &directory) -> Flag {
  return std::ranges::any_of(LAUNCHER::runs, [&](const Run &run) {
    return !RUNS::GET::over(run) && RUNS::GET::within(run, directory);
  });
}
}  // namespace
}  // namespace LAUNCHER::BACK

auto LAUNCHER::BACK::turn(const String &directory) -> Status {
  const String leaf = LAUNCHER::GET::leaf(directory);
  const String version = GET::version(directory);
  if (version.empty() || !GET::barred(directory).empty()) return 1;
  const String own = read(directory).release;
  const Flag again = returning(directory, version);
  refusal = {};
  if (exchange(seats(leaf)) != 0) {
    refusal = {directory, UNINSTALL::GET::denied(leaf) ? DENIED : HELD};
    return 1;
  }
  forget(leaf);
  if (!again) KEPT::set(LEFT + leaf, own);
  LAUNCHER::scan();
  return 0;
}

void LAUNCHER::BACK::forget(const String &leaf) {
  lapse();
  KEPT::drop(LEFT + leaf);
}

auto LAUNCHER::BACK::GET::version(const String &directory) -> String {
  const String leaf = LAUNCHER::GET::leaf(directory);
  if (leaf.empty() || EDITION::GET::limited() || !KEPT::GET::on(KEEPS))
    return {};
  const Bundle kept = read(seats(leaf).kept);
  if (!kept.whole || STORE::GET::above(kept.engine)) return {};
  return kept.release == read(directory).release ? String() : kept.release;
}

auto LAUNCHER::BACK::GET::offered(const String &directory) -> String {
  const String kept = version(directory);
  if (kept.empty()) return {};
  return TEXT::fill(returning(directory, kept) ? FORTH : TO, kept);
}

auto LAUNCHER::BACK::GET::barred(const String &directory) -> String {
  if (runs(directory)) return TEXT::BARRED::RUNNING;
  if (QUEUE::GET::underway(LAUNCHER::GET::leaf(directory)))
    return TEXT::BARRED::BUSY;
  return LINE::GET::renewing() ? TEXT::BARRED::ISLANDS : String();
}

auto LAUNCHER::BACK::GET::left(const String &leaf) -> String {
  return KEPT::GET::value(LEFT + leaf);
}

auto LAUNCHER::BACK::GET::refused(const String &directory) -> String {
  const Flag own = refusal.told != nullptr && refusal.directory == directory;
  return own ? TEXT::get(refusal.told) : String();
}
