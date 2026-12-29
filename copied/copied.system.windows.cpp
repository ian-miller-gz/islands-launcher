// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "copied.internal.hpp"

#if SR_PLATFORM == SR_WINDOWS
#define NOMINMAX
#define NOUSER
#include <windows.h>

#include <cstdlib>

namespace LAUNCHER::COPIED {
namespace {
constexpr STRING::Hot SEAT = "SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion";
constexpr STRING::Hot RELEASE = "DisplayVersion", BUILD = "CurrentBuild";
constexpr STRING::Hot SIGNED = "USERNAME";
constexpr DWORD WIDE = 128, LIMIT = 32768;

auto registered(STRING::Hot name) -> String {
  Char value[WIDE] = {};
  DWORD size = WIDE;
  const LSTATUS answer = RegGetValueA(
    HKEY_LOCAL_MACHINE, SEAT, name, RRF_RT_REG_SZ, nullptr, value, &size);
  return answer == ERROR_SUCCESS ? String(value) : String();
}
}  // namespace
}  // namespace LAUNCHER::COPIED

auto LAUNCHER::COPIED::GET::system() -> String {
  const String release = registered(RELEASE), build = registered(BUILD);
  if (release.empty() || build.empty()) return {};
  return TEXT::fill("copied.windows", release, build);
}

auto LAUNCHER::COPIED::brief(const String &folder) -> String {
  String name(LIMIT, '\0');
  const DWORD size = GetShortPathNameA(folder.c_str(), name.data(), LIMIT);
  if (size == 0 || size >= LIMIT) return folder;
  name.resize(size);
  return name;
}

auto LAUNCHER::COPIED::account() -> String {
  const Char *said = std::getenv(SIGNED);
  return said ? String(said) : String();
}
#endif
