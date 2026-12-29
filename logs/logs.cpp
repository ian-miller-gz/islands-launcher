// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
auto begun(const Run &run) -> Tab & {
  Entry bundle = {.directory = run.directory};
  identify(bundle);
  tabs.push_back(
    {.process = run.process,
     .directory = run.directory,
     .version = bundle.release});
  return tabs.back();
}

void finish(Tab &tab, const Run &run, Flag unknown) {
  const Flag own = !unknown || RUNS::GET::wrote(run);
  if (own) take(tab.text, tab.path);
  if (tab.text.read == 0) tab.path.clear();
  tab.finished = true;
  tab.ended = CLOCK::GET::elapsed();
  tab.seen = viewed(tab);
}

void follow(Tab &tab, const Run &run) {
  if (!tab.path.empty()) tab.path = run.log;
}

void tend(Tab &tab, const Run &run) {
  if (tab.finished) return follow(tab, run);
  const Flag unknown = tab.stage == Stage::STARTING;
  tab.name = run.name;
  tab.stage = run.stage;
  if (tab.path != run.log) {
    tab.path = run.log;
    tab.text = {};
    tab.copy = numbered(run);
  }
  if (RUNS::GET::over(run)) finish(tab, run, unknown);
}

void prune() {
  while (tabs.size() - GET::running() > KEPT) {
    const auto oldest = std::ranges::min_element(tabs, {}, [](const Tab &tab) {
      return std::pair(!tab.finished, tab.ended);
    });
    close(oldest->process);
  }
}
}  // namespace
}  // namespace LAUNCHER::LOGS

void LAUNCHER::LOGS::poll() {
  for (const Run &run : runs) {
    Tab *tab = known(run.process);
    tend(tab == nullptr ? begun(run) : *tab, run);
  }
  prune();
  side();
}

void LAUNCHER::LOGS::close(Whole process) {
  const auto at = std::ranges::find(tabs, process, &Tab::process);
  if (at == tabs.end() || !at->finished) return;
  const Flag shown = &*at == GET::shown();
  const auto next = tabs.erase(at);
  RUNS::drop(process);
  if (!shown || tabs.empty()) return side();
  turn(next == tabs.end() ? tabs.back().process : next->process);
}
