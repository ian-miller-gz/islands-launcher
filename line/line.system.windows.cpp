// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

#if SR_PLATFORM == SR_WINDOWS

namespace fs = std::filesystem;

namespace LAUNCHER::LINE {
const STRING::Hot RUNNER =
  "powershell -NoProfile -ExecutionPolicy Bypass -File ";
const STRING::Hot SEATED = "installer\\install.ps1";
const STRING::Hot CHANNEL = " -Channel ", WAIT = " -Wait ";
const STRING::Hot RESTART = " -Restart";
const STRING::Hot DEAF = " < NUL", STATUS = "%errorlevel%";
}  // namespace LAUNCHER::LINE

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr STRING::Hot OWN = ".update";
constexpr STRING::Hot FOLDERS[] = {"TMP", "TEMP"};
}  // namespace

const std::span<const STRING::Hot> TEMPORARY = FOLDERS;
const STRING::Hot DETACHED = "start \"\" /b /d \"%TEMP%\" cmd /v:on /c \"";
const STRING::Hot ASSIGN = "set \"", VALUE = "=", ASSIGNED = "\"&";
const STRING::Hot REPORTED =
  " > islands.update 2>&1 & echo ended !errorlevel! >> islands.update\"";
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::file() -> fs::path {
  std::error_code slip;
  return fs::temp_directory_path(slip) / UPDATED;
}

auto LAUNCHER::LINE::INSTALLER::folder() -> fs::path {
  std::error_code slip;
  return fs::temp_directory_path(slip) / (String(UPDATED) + OWN);
}
#endif
