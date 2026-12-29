// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

#if SR_PLATFORM == SR_WINDOWS
#include <cartridge/instances.hpp>
#define NOMINMAX
#define NOUSER
#include <windows.h>

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr UINT ENDED = 1;
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::works() -> Flag {
  const Whole process = holder();
  return !report().ended && process != 0 && INSTANCES::alive(process);
}

auto LAUNCHER::LINE::INSTALLER::stop() -> Flag {
  const Report first = report();
  if (first.ended) return true;
  if (!first.ready.empty() || holder() == 0) return false;
  const HANDLE opened =
    OpenProcess(PROCESS_TERMINATE, FALSE, static_cast<DWORD>(holder()));
  if (opened == nullptr) return false;
  const Flag ended = TerminateProcess(opened, ENDED) != 0;
  CloseHandle(opened);
  return ended;
}
#endif
