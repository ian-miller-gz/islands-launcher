// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot ISLANDS = "side.islands";
constexpr STRING::Hot DETAIL = "everything.islands";
constexpr STRING::Hot NEWER = "everything.ready";
constexpr STRING::Hot CURRENT = "store.current";
constexpr STRING::Hot ONE = "everything.closing.one";
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::stands() -> Flag {
  return LINE::stands && !EDITION::GET::limited();
}

auto LAUNCHER::LINE::GET::update() -> Flag {
  return stands() && !LINE::wanted.empty() && LINE::wanted != held();
}

auto LAUNCHER::LINE::GET::carried(const String &version) -> Flag {
  if (!STORE::GET::newer(version, held())) return true;
  return update() && !STORE::GET::newer(version, LINE::wanted);
}

auto LAUNCHER::LINE::GET::verdict() -> STORE::Verdict {
  if (update())
    return {
      .act = STORE::Act::UPDATE,
      .live = true,
      .style = STYLES::INK,
      .text = TEXT::get(NEWER)};
  return {.style = STYLES::MARK, .text = TEXT::get(CURRENT)};
}

auto LAUNCHER::LINE::GET::cells() -> STORE::Cells {
  return {
    .leaf = ITEM,
    .name = TEXT::get(ISLANDS),
    .detail = TEXT::get(DETAIL),
    .held = held(),
    .offered = update() ? LINE::wanted : held(),
    .line = followed == STABLE ? String() : called(followed)};
}

auto LAUNCHER::LINE::GET::awaited() -> String {
  const Whole standing = RUNS::GET::standing();
  if (standing == 0) return {};
  if (standing > 1) return TEXT::fill(WAITING, standing);
  return TEXT::fill(ONE, RUNS::GET::called());
}

auto LAUNCHER::LINE::GET::told() -> String {
  const String step = STORE::GET::step();
  const Flag waits = step == WAITING;
  if (waits || step == EXCHANGING)
    if (const String programs = awaited(); !programs.empty()) return programs;
  return TEXT::shown(waits ? String(STORE::ASKING) : step);
}
