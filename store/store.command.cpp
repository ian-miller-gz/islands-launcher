// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot DONE = "[store] done";
constexpr Whole KEEP = 12;
constexpr Whole REFUSAL = 1;

SHELL::OS::Process shell;
Flag awaiting = false;
}  // namespace
}  // namespace LAUNCHER::STORE

void LAUNCHER::STORE::note(const String &line) {
  COMMAND::lines.push_back(line);
  if (COMMAND::lines.size() > KEEP)
    COMMAND::lines.erase(COMMAND::lines.begin());
}

void LAUNCHER::STORE::COMMAND::begin(const String &command) {
  lines.clear();
  awaiting = !command.empty();
  if (!awaiting) return;
  WORK::open(shell);
  SHELL::OS::PROCESS::feed(shell, command + "; echo \"" + DONE + " $?\"");
}

auto LAUNCHER::STORE::COMMAND::wait() -> Whole {
  if (!awaiting) return 0;
  if (!SHELL::OS::PROCESS::running(shell)) return REFUSAL;
  const String head = String(DONE) + " ";
  for (const String &line : SHELL::OS::PROCESS::harvest(shell)) {
    if (line.starts_with(head))
      return STRING::number<Whole>(line.substr(head.size()));
    note(line);
  }
  return ISLANDS::SELECT::NONE;
}

void LAUNCHER::STORE::COMMAND::leave(const String &folder) {
  WORK::leave(shell, folder);
  awaiting = false;
}
