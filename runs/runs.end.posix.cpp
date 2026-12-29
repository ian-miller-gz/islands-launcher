// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "runs.internal.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <signal.h>

auto LAUNCHER::RUNS::PROCESS::end(Whole process) -> Flag {
  return kill(static_cast<pid_t>(process), SIGKILL) == 0;
}
#endif
