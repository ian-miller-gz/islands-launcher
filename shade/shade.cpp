// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <common.hpp>
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::SHADE {
namespace {
auto file() -> String {
  const fs::path path = fs::path(COMMON::STATE) / PATH;
  std::error_code slip;
  fs::create_directories(path.parent_path(), slip);
  return path.string();
}

auto named() -> String {
  return GUI::GET::theme() == GUI::DARK ? DARK : LIGHT;
}
}  // namespace
}  // namespace LAUNCHER::SHADE

void LAUNCHER::SHADE::read(STRING::Hot assets) {
  SYSTEMS::seat(assets);
  IO::STREAMS::Input in(file());
  String line, key, value;
  while (std::getline(in, line)) {
    if (!STRING::pair(LAUNCHER::GET::bare(line), key, value)) continue;
    if (key == THEME && (value == LIGHT || value == DARK)) worn = value;
    if (key == CHOICE && std::ranges::find(CHOICES, value) != std::end(CHOICES))
      choice = value;
  }
  if (choice != SYSTEM) worn = choice;
  GUI::theme(worn == DARK ? GUI::DARK : GUI::LIGHT);
  if (choice == SYSTEM) SYSTEMS::ask();
}

void LAUNCHER::SHADE::write() {
  IO::STREAMS::Output out(file());
  if (!out) return;
  out << THEME << ": " << worn << "\n" << CHOICE << ": " << choice << "\n";
}

void LAUNCHER::SHADE::wear(const String &shade) {
  if (shade != LIGHT && shade != DARK) return;
  if (shade != named()) GUI::theme(shade == DARK ? GUI::DARK : GUI::LIGHT);
  if (shade == worn) return;
  worn = shade;
  write();
}

auto LAUNCHER::SHADE::click(const String &id) -> Flag {
  for (STRING::Hot each : CHOICES) {
    if (id != IDS::SHADE::door(each)) continue;
    choice = each;
    write();
    if (choice == SYSTEM)
      SYSTEMS::ask();
    else
      wear(choice);
    return true;
  }
  return false;
}
