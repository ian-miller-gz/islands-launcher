// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <signal.h>
#include <unistd.h>

namespace LAUNCHER::LINE::INSTALLER {
namespace {
auto stands(Whole group) -> Flag {
  const auto leader = static_cast<pid_t>(group);
  return leader > 1 && getpgid(leader) == leader;
}
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::works() -> Flag {
  const Whole group = report().group, process = holder();
  return stands(group) && process != 0 &&
         getpgid(static_cast<pid_t>(process)) == static_cast<pid_t>(group);
}

auto LAUNCHER::LINE::INSTALLER::stop() -> Flag {
  const Report first = report();
  if (first.ended) return true;
  if (!stands(first.group)) return false;
  const auto group = static_cast<pid_t>(first.group);
  kill(-group, SIGSTOP);
  const Flag held = report().ready.empty();
  kill(-group, held ? SIGKILL : SIGCONT);
  if (held) clear({beside(NEXT), beside(LOCK)});
  return held;
}
#endif
