// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot READY = "store.ready";
constexpr STRING::Hot BEYOND = "everything.beyond";
constexpr STRING::Hot NEEDS = "everything.needs";
constexpr STRING::Hot CURRENT = "store.current";
constexpr STRING::Hot COMPILED = "store.compiled";
constexpr STRING::Hot MISSING = "store.absent";

struct Line {
  auto (*holds)(Whole row) -> Flag;
  STRING::Hot key;
  Act act = Act::NONE;
  Flag live = false;
  STRING::Hot style = STYLES::MUTED;
};

template <const STRING::Hot &KEY>
auto stands(Whole row) -> Flag {
  return offers[row].state.key == KEY;
}

auto needs(Whole row) -> Flag { return GET::above(offers[row].engine); }

template <auto (*HOLDS)(Whole row)->Flag>
auto newer(Whole row) -> Flag {
  return GET::update(row) && HOLDS(row);
}

auto silent(Whole row) -> Flag {
  return stands<UNREACHED>(row) || offers[row].name.empty();
}

constexpr Line LINES[] = {
  {newer<GET::beyond>, BEYOND, Act::UPDATE},
  {newer<needs>, NEEDS, Act::UPDATE, true, STYLES::INK},
  {[](Whole row) { return GET::update(row); }, READY, Act::UPDATE, true,
   STYLES::INK},
  {[](Whole row) { return offers[row].installed; }, CURRENT, Act::UNINSTALL,
   true, STYLES::MARK},
  {stands<ELSEWHERE>, ELSEWHERE},
  {stands<REFUSED>, REFUSED},
  {GET::beyond, BEYOND, Act::INSTALL},
  {needs, NEEDS, Act::INSTALL, true},
  {stands<REACHING>, REACHING, Act::INSTALL},
  {silent, UNREACHED, Act::INSTALL},
  {[](Whole row) { return ASSET::compiled(offers[row]); }, COMPILED,
   Act::INSTALL, true},
  {[](Whole) { return true; }, MISSING, Act::INSTALL, true}};

auto barred(Whole row, Act act) -> Flag {
  if (act != Act::UNINSTALL) return false;
  return LINE::GET::renewing() || RUNS::GET::standing(GET::placed(offers[row]));
}

auto mendable(const String &leaf) -> Flag {
  const Whole row = GET::listed(leaf);
  return row >= offers.size() || !GET::beyond(row);
}

auto worded(const Line &line, Whole row) -> String {
  if (String(BEYOND) != line.key) return TEXT::get(line.key);
  return TEXT::fill(line.key, offers[row].engine);
}

auto queued(const String &leaf) -> Verdict {
  const Flag works = QUEUE::GET::underway(leaf);
  return {
    .act = works ? Act::CANCEL : Act::RETRY,
    .live = works ? QUEUE::GET::stoppable(leaf) : mendable(leaf),
    .style = works ? STYLES::MUTED : STYLES::FAULT,
    .text = QUEUE::GET::told(leaf)};
}
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::GET::verdict(const String &leaf) -> Verdict {
  if (QUEUE::GET::item(leaf)) return queued(leaf);
  if (leaf == LINE::ITEM) return LINE::GET::verdict();
  const Whole row = listed(leaf);
  if (row >= offers.size()) return {};
  for (const Line &line : LINES) {
    if (!line.holds(row)) continue;
    return {
      .act = line.act,
      .live = line.live && !barred(row, line.act),
      .style = line.style,
      .text = worded(line, row)};
  }
  return {};
}
