// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/constants.hpp>

#include "../cartridge.hpp"
#include "line.internal.hpp"

#if SR_PLATFORM != SR_WINDOWS

namespace fs = std::filesystem;

namespace LAUNCHER::LINE {
const STRING::Hot RUNNER = "sh ", SEATED = "installer/install.sh";
const STRING::Hot CHANNEL = " --channel ", WAIT = " --wait ";
const STRING::Hot RESTART = " --restart";
const STRING::Hot DEAF = " < /dev/null", STATUS = "$?";
}  // namespace LAUNCHER::LINE

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr STRING::Hot OWN = ".update", LOGS = "logs";
constexpr STRING::Hot FOLDERS[] = {"TMPDIR"};
}  // namespace

const std::span<const STRING::Hot> TEMPORARY = FOLDERS;
const STRING::Hot DETACHED = "setsid nohup sh -c 'echo began $$; ";
const STRING::Hot ASSIGN = "export ", VALUE = "=\"", ASSIGNED = "\"; ";
const STRING::Hot REPORTED =
  "; echo ended $?' > logs/islands.update 2>&1 < /dev/null &";
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::file() -> fs::path {
  return fs::path(COMMON::HOME) / LOGS / UPDATED;
}

auto LAUNCHER::LINE::INSTALLER::folder() -> fs::path { return beside(OWN); }
#endif
