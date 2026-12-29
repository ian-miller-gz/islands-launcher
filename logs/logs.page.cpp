// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr STRING::Hot LINE = "lines.";
constexpr TEXT::Label LABELS[] = {
  {IDS::EMPTYLINE, "logs.empty"}, {IDS::FOLLOW, "logs.newest"}};

void follow() {
  if (Tab *tab = GET::current()) tab->following = true;
}

void pick(Whole slot) { turn(nodes[slot]); }

void leave(Whole slot) { close(nodes[slot]); }

constexpr Click CLICKS[] = {{IDS::FOLLOW, follow}};
constexpr Bank BANKS[] = {
  {IDS::TAB, SLOTS, pick}, {IDS::TABCLOSE, SLOTS, leave}};
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::refresh() {
  TEXT::lay(document, LABELS);
  Tab *tab = GET::current();
  LAUNCHER::show(document, IDS::EMPTY, tab == nullptr);
  LAUNCHER::show(document, IDS::JOURNAL, tab != nullptr);
  if (tab == nullptr) return;
  scroll(*tab);
  look(*tab);
  head(*tab, strip());
  COPIED::refresh();
  stand(*tab);
}

auto LAUNCHER::LOGS::click(const String &id) -> Flag {
  if (id.starts_with(LINE)) return press(), true;
  return pressed(CLICKS, id) || pressed(BANKS, id) || COPIED::click(id);
}

auto LAUNCHER::LOGS::key(const INPUT::KEYS::Event &event) -> Flag {
  const Flag west = event.action == INPUT::KEYS::LEFT;
  if (!west && event.action != INPUT::KEYS::RIGHT) return false;
  const auto at = std::ranges::find_if(
    tabs, [](const Tab &tab) { return &tab == GET::shown(); });
  if (at == tabs.end()) return true;
  if (west && at != tabs.begin()) turn(std::prev(at)->process);
  if (!west && std::next(at) != tabs.end()) turn(std::next(at)->process);
  return true;
}
