// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::COMMANDS {
namespace {
using Given = auto (*)() -> const Vector<SHELL::Command> &;

constexpr Given CONTEXTS[] = {
  GET::ground,          WIDE::GET::commands,
  KEYS::GET::commands,  TIPS::GET::commands,
  GET::nodes,           MARK::GET::commands,
  BEAMS::GET::commands, PICTURES::GET::commands,
  PAGES::GET::commands, COPIED::GET::commands,
  LINE::GET::commands,  SETTINGS::GET::commands,
};

auto gathered() -> Vector<SHELL::Command> {
  Vector<SHELL::Command> all;
  for (const Given given : CONTEXTS)
    for (const SHELL::Command &command : given()) all.push_back(command);
  return all;
}
}  // namespace
}  // namespace LAUNCHER::COMMANDS

auto LAUNCHER::COMMANDS::table() -> const Vector<SHELL::Command> & {
  static const Vector<SHELL::Command> all = gathered();
  return all;
}
