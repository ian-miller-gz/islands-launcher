// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

namespace LAUNCHER::STORE::WORK {
namespace {
constexpr Float PATIENCE = 3.0f;
constexpr Whole TRIES = 300;
constexpr Whole PAUSE = 10'000;

struct Leaving {
  pid_t group;
  String folder;
  Float since;
  Flag killed = false;
};

Vector<Leaving> gone;

auto ended(const Leaving &one) -> Flag {
  waitpid(one.group, nullptr, WNOHANG);
  if (kill(-one.group, 0) == 0) return false;
  if (!one.killed && !one.folder.empty()) STAGE::keep(one.folder);
  return true;
}

void cut(Leaving &one) {
  kill(-one.group, SIGKILL);
  one.killed = true;
}
}  // namespace
}  // namespace LAUNCHER::STORE::WORK

void LAUNCHER::STORE::WORK::leave(
  SHELL::OS::Process &shell, const String &folder) {
  if (!SHELL::OS::PROCESS::running(shell)) return;
  kill(-shell.child, SIGTERM);
  ::close(shell.in), ::close(shell.out);
  gone.push_back(
    {.group = shell.child, .folder = folder, .since = CLOCK::GET::elapsed()});
  shell = {};
}

void LAUNCHER::STORE::WORK::poll() {
  std::erase_if(gone, ended);
  for (Leaving &one : gone)
    if (CLOCK::GET::elapsed() - one.since > PATIENCE) cut(one);
}

void LAUNCHER::STORE::WORK::close() {
  std::erase_if(gone, ended);
  for (Whole tried = 0; tried < TRIES && !gone.empty(); tried += 1) {
    usleep(PAUSE);
    std::erase_if(gone, ended);
  }
  for (Leaving &one : gone) cut(one);
}

auto LAUNCHER::STORE::WORK::GET::leaving() -> Flag { return !gone.empty(); }
#endif
