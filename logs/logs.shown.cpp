// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cctype>
#include <ranges>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
Whole chosen = 0;

using Holds = auto (*)(const Tab &tab) -> Flag;

auto youngest(Holds holds) -> Whole {
  for (const Tab &tab : std::views::reverse(tabs))
    if (holds(tab)) return tab.process;
  return 0;
}

auto unseen(const Tab &tab) -> Flag {
  const Run *run = RUNS::GET::run(tab.process);
  return tab.stage == Stage::FELL && !tab.seen && run != nullptr &&
         !run->cleared;
}

auto shown(const Tab &tab) -> Flag { return tab.process == chosen; }

auto runs(const Tab &tab) -> Flag { return !tab.finished; }

auto any(const Tab &) -> Flag { return true; }

constexpr Holds FIRST[] = {unseen, shown, runs, any};
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::settle() {
  const String subject = PAGES::GET::subject();
  if (!subject.empty()) return show(subject);
  Whole found = 0;
  for (const Holds holds : FIRST)
    if (found == 0) found = youngest(holds);
  turn(found);
}

void LAUNCHER::LOGS::turn(Whole process) {
  Tab *tab = known(process);
  if (tab == nullptr) return;
  chosen = process;
  tab->seen = true;
  side();
}

void LAUNCHER::LOGS::show(const String &subject) {
  for (const Run &run : LAUNCHER::runs)
    if (subject == run.log || subject == std::to_string(run.process))
      return turn(run.process);
}

auto LAUNCHER::LOGS::viewed(const Tab &tab) -> Flag {
  return shown(tab) && !PAGES::GET::veiled() &&
         PAGES::GET::document() == document;
}

auto LAUNCHER::LOGS::known(Whole process) -> Tab * {
  const auto at = std::ranges::find(tabs, process, &Tab::process);
  return at == tabs.end() ? nullptr : &*at;
}

auto LAUNCHER::LOGS::GET::current() -> Tab * {
  if (known(chosen) == nullptr) settle();
  return known(chosen);
}

auto LAUNCHER::LOGS::GET::shown() -> const Tab * { return known(chosen); }

auto LAUNCHER::LOGS::GET::tab(const String &id) -> const Tab * {
  const Whole digits = id.find_last_not_of("0123456789") + 1;
  if (!id.starts_with(IDS::TAB) || digits == id.size()) return nullptr;
  const auto slot = STRING::number<Whole>(id.substr(digits));
  return slot < SLOTS ? known(nodes[slot]) : nullptr;
}
