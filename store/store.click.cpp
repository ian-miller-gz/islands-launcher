// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr Float REST = 0.5f;
constexpr Float LONG = -REST;

void take(const String &leaf) { remove(GET::listed(leaf)); }

struct Deed {
  Act act;
  void (*run)(const String &leaf);
};

constexpr Deed DEEDS[] = {
  {Act::INSTALL, QUEUE::add},
  {Act::UPDATE, QUEUE::add},
  {Act::RETRY, QUEUE::add},
  {Act::CANCEL, QUEUE::cancel},
  {Act::UNINSTALL, take}};

struct Seen {
  Act act;
  Float since;
};

Map<String, Seen> seen;

auto resting(const String &leaf, Act act) -> Flag {
  const auto found = seen.find(leaf);
  return found == seen.end() || found->second.act != act ||
         CLOCK::GET::elapsed() - found->second.since < REST;
}

void strike(Whole at) {
  const String leaf = GET::seated(at);
  const Act act = GET::verdict(leaf).act;
  if (!resting(leaf, act)) press(leaf, act);
}

constexpr Bank BANKS[] = {{IDS::ACT, SEATS::ROWS, strike}};
}  // namespace
}  // namespace LAUNCHER::STORE

auto LAUNCHER::STORE::click(const String &id) -> Flag {
  if (id.starts_with(IDS::TURN)) return SEATS::press(), true;
  return KNOWN::click(id) || EVERYTHING::click(id) || pressed(BANKS, id);
}

void LAUNCHER::STORE::press(const String &leaf, Act act) {
  const Verdict verdict = GET::verdict(leaf);
  if (!verdict.live || verdict.act != act) return;
  for (const Deed &deed : DEEDS)
    if (deed.act == act) return deed.run(leaf);
}

void LAUNCHER::STORE::watch(const String &leaf, Act act) {
  const Float now = CLOCK::GET::elapsed();
  const auto [found, first] =
    seen.try_emplace(leaf, Seen{.act = act, .since = now + LONG});
  if (!first && found->second.act != act) found->second = {act, now};
}

void LAUNCHER::STORE::visit() {
  seen.clear();
  settle();
  KNOWN::refresh(false);
  seek();
}
