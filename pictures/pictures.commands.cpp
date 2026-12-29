// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"

namespace LAUNCHER::PICTURES {
namespace {
constexpr STRING::Hot ABSENT = "none";

auto told(const Picture &picture) -> String {
  if (picture.atlas.empty()) return ABSENT;
  return std::format("{} {}x{}", picture.atlas, picture.own.w, picture.own.h);
}

void pictures(SHELL::Session &session) {
  for (const Entry &entry : entries)
    if (entry.bundle)
      session.print(
        std::format(
          "{}\t{}\t{}", entry.directory, told(get(entry, LOGO)),
          told(get(entry, PREVIEW))));
}
}  // namespace
}  // namespace LAUNCHER::PICTURES

auto LAUNCHER::PICTURES::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"pictures", "",
     pictures}};
  return table;
}
