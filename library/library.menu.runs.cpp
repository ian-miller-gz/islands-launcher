// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>

#include "../cartridge.hpp"
#include "library.menu.internal.hpp"

namespace LAUNCHER::LIBRARY::OFFER {
namespace {
constexpr STRING::Hot UNSTARTED = "menu.unstarted";

auto newest(const String &directory) -> const Run * {
  for (const Run &run : std::views::reverse(LAUNCHER::runs))
    if (RUNS::GET::copy(run, directory)) return &run;
  return nullptr;
}

auto stoppable(const Run &run) -> Flag {
  const auto *standing = ENDINGS::GET::standing(run);
  return standing != nullptr && standing->run == ENDINGS::stop;
}

auto sole(const String &directory) -> const Run * {
  if (RUNS::GET::count(directory) != 1) return nullptr;
  for (const Run &run : LAUNCHER::runs)
    if (RUNS::GET::copy(run, directory) && stoppable(run)) return &run;
  return nullptr;
}

}  // namespace
}  // namespace LAUNCHER::LIBRARY::OFFER

void LAUNCHER::LIBRARY::OFFER::logging(
  const Entry &entry, Vector<MENU::Act> &acts) {
  if (PAGES::GET::page(PAGES::LOGS) == nullptr) return;
  const Flag started = newest(entry.directory) != nullptr;
  acts.push_back(
    {.text = TEXT::get(TEXT::RUNS::LOG),
     .bar = started ? String() : TEXT::get(UNSTARTED),
     .run = [](const String &subject) {
       if (const Run *run = newest(subject)) STRIP::open(*run);
     }});
}

void LAUNCHER::LIBRARY::OFFER::stopping(
  const Entry &entry, Vector<MENU::Act> &acts) {
  if (sole(entry.directory) == nullptr) return;
  acts.push_back(
    {.text = TEXT::get(TEXT::RUNS::STOP), .run = [](const String &subject) {
       if (const Run *run = sole(subject)) ENDINGS::stop(run->process);
     }});
}
