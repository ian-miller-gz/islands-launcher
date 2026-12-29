// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
auto tabbed(const Run &run) -> Tab {
  const Tab *tab = known(run.process);
  if (tab != nullptr) return {.name = tab->name, .copy = tab->copy};
  return {.name = run.name, .copy = numbered(run)};
}
}  // namespace
}  // namespace LAUNCHER::LOGS

auto LAUNCHER::LOGS::numbered(const Run &run) -> Whole {
  const auto name = std::filesystem::path(run.directory).filename().string();
  const auto stem = std::filesystem::path(run.log).stem().string();
  if (!stem.starts_with(name) || stem.size() <= name.size()) return 1;
  return std::max<Whole>(
    STRING::number<Whole>(stem.substr(name.size() + 1)), 1);
}

auto LAUNCHER::LOGS::GET::called(const Tab &tab) -> String {
  return tab.copy > 1 ? TEXT::fill("logs.copy", tab.name, tab.copy) : tab.name;
}

auto LAUNCHER::LOGS::GET::called(const Tab &tab, Whole letters) -> String {
  Tab cut = {.copy = tab.copy};
  const Whole taken = called(cut).size();
  cut.name =
    LAUNCHER::GET::shortened(tab.name, std::max(letters, taken + 1) - taken);
  return called(cut);
}

auto LAUNCHER::LOGS::GET::called(const Run &run) -> String {
  return called(tabbed(run));
}

auto LAUNCHER::LOGS::GET::called(const Run &run, Whole letters) -> String {
  return called(tabbed(run), letters);
}
