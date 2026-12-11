// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::SHADE::SYSTEMS {
namespace {
constexpr STRING::Hot SAID = "scheme ";
#if SR_PLATFORM == SR_WINDOWS
constexpr STRING::Hot RUNNER = "cmd /c ";
constexpr STRING::Hot PROBE = "scheme.cmd";
#else
constexpr STRING::Hot RUNNER = "sh ";
constexpr STRING::Hot PROBE = "scheme.sh";
#endif

SHELL::OS::Process shell;
String command;
}  // namespace
}  // namespace LAUNCHER::SHADE::SYSTEMS

void LAUNCHER::SHADE::SYSTEMS::seat(STRING::Hot assets) {
  command = String(RUNNER) + "\"" + assets + PROBE + "\"";
}

void LAUNCHER::SHADE::SYSTEMS::ask() {
  if (command.empty()) return;
  if (!SHELL::OS::PROCESS::running(shell)) SHELL::OS::PROCESS::spawn(shell);
  if (SHELL::OS::PROCESS::running(shell))
    SHELL::OS::PROCESS::feed(shell, command);
}

auto LAUNCHER::SHADE::SYSTEMS::answer() -> String {
  String said;
  if (!SHELL::OS::PROCESS::running(shell)) return said;
  const String head = SAID;
  for (const String &line : SHELL::OS::PROCESS::harvest(shell))
    if (line.starts_with(head)) said = line.substr(head.size());
  while (!said.empty() && said.back() == ' ') said.pop_back();
  return said;
}
