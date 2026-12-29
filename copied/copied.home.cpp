// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <common/platform/paths.hpp>
#include <filesystem>

#include "../cartridge.hpp"
#include "copied.internal.hpp"

auto LAUNCHER::COPIED::driven(const String &home) -> Flag {
  constexpr Char DRIVE = ':';
  return home.size() > 1 && home[1] == DRIVE;
}

auto LAUNCHER::COPIED::cleaned(const String &text) -> String {
  const String home = COMMON::PLATFORM::home();
  std::error_code slip;
  const auto real = std::filesystem::weakly_canonical(home, slip).string();
  Vector<String> homes = {home, real, brief(home)};
  std::ranges::sort(homes, std::ranges::greater{}, &String::size);
  String clean = text;
  for (const String &each : homes) clean = GET::hidden(clean, each);
  return GET::hidden(clean, account(), driven(home));
}
