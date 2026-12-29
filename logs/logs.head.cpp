// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr STRING::Hot PARTIAL = "logs.partial";
constexpr STRING::Hot NONE = "logs.lineless", MISSING = "logs.missing";
constexpr Float WEST = 24, APART = 16, EAST = 304;

struct Drop {
  STRING::Hot id;
  Float below;
};

constexpr Drop DROPS[] = {{IDS::HEADRULE, 0},   {IDS::LOGHEAD, 1},
                          {IDS::SUBJECT, 15},   {IDS::COPYLOG, 8},
                          {IDS::OPENFOLDER, 8}, {IDS::LOGSTATE, 17},
                          {IDS::LINES, 48},     {IDS::LINELESS, 56}};

auto stands(const Tab &tab) -> STRING::Hot {
  if (tab.stage == Stage::FELL) return TEXT::RUNS::FELL;
  if (tab.stage == Stage::CLOSED) return TEXT::RUNS::CLOSED;
  const Run *run = RUNS::GET::run(tab.process);
  const auto *found = run ? ENDINGS::GET::standing(*run) : nullptr;
  return found ? found->text : TEXT::RUNS::CLOSING;
}

auto told(const Tab &tab) -> String {
  const String state = GET::standing(tab);
  return tab.text.left > 0 ? TEXT::fill(PARTIAL, state) : state;
}

auto reach(STRING::Hot label, const String &text) -> Float {
  return static_cast<Float>(text.size()) *
         LAUNCHER::GET::advance(document, label);
}
}  // namespace
}  // namespace LAUNCHER::LOGS

auto LAUNCHER::LOGS::GET::named(const Tab &tab) -> String {
  const String name = called(tab);
  return tab.version.empty() ? name
                             : TEXT::fill("logs.subject", name, tab.version);
}

auto LAUNCHER::LOGS::GET::standing(const Tab &tab) -> String {
  return TEXT::get(stands(tab));
}

void LAUNCHER::LOGS::head(const Tab &tab, Float rule) {
  for (const Drop &drop : DROPS) lower(document, drop.id, rule + drop.below);
  const String state = told(tab);
  const Float room = PAGES::GET::frame().log.w - WEST - APART -
                     reach(IDS::LOGSTATE, state) - EAST;
  const String name =
    LAUNCHER::GET::fitted(document, IDS::SUBJECT, GET::named(tab), room);
  slide(document, IDS::LOGSTATE, WEST + reach(IDS::SUBJECT, name) + APART);
  GUI::set(document, IDS::SUBJECT, GUI::Text{name});
  GUI::set(document, IDS::LOGSTATE, GUI::Text{state});
  GUI::set(
    document, IDS::LOGSTATE,
    GUI::Style{tab.stage == Stage::FELL ? STYLES::FAULT : STYLES::MUTED});
  const Flag bare = tab.text.rows.empty();
  LAUNCHER::show(document, IDS::LINES, !bare);
  LAUNCHER::show(document, IDS::LINELESS, bare);
  const Flag missing = tab.finished && tab.path.empty();
  GUI::set(
    document, IDS::LINELESS, GUI::Text{TEXT::get(missing ? MISSING : NONE)});
  LAUNCHER::show(document, IDS::FOLLOW, !bare && !tab.following);
}
