// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"

namespace LAUNCHER::SETTINGS {
namespace {
constexpr STRING::Hot FOLLOWED = " followed";

void answer(SHELL::Session &session) {
  for (const Row &row : GET::rows()) {
    if (row.values.empty()) continue;
    const String held = GET::held(row);
    const Flag system = held == SHADE::SYSTEM;
    const Flag chosen = !system && !KEPT::GET::absent(row.key);
    session.print(
      std::format(
        "{} {}{}", row.id, system ? SHADE::worn : held,
        chosen ? "" : FOLLOWED));
  }
}
}  // namespace
}  // namespace LAUNCHER::SETTINGS

auto LAUNCHER::SETTINGS::GET::commands() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> table = {
    {"settings", "", answer}};
  return table;
}
