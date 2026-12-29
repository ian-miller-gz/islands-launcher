// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "runs.internal.hpp"

#if SR_PLATFORM == SR_WINDOWS
#define NOMINMAX
#define NOUSER
#include <windows.h>

namespace LAUNCHER::RUNS::PROCESS {
namespace {
constexpr UINT INSISTED = 1;
}  // namespace
}  // namespace LAUNCHER::RUNS::PROCESS

auto LAUNCHER::RUNS::PROCESS::end(Whole process) -> Flag {
  const HANDLE opened =
    OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(process));
  if (opened == nullptr) return false;
  const Flag ended = TerminateProcess(opened, INSISTED) != 0;
  CloseHandle(opened);
  return ended;
}
#endif
