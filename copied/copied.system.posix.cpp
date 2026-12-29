// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "copied.internal.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <sys/utsname.h>

#include <cstdlib>

namespace LAUNCHER::COPIED {
namespace {
constexpr STRING::Hot FILES[] = {"/etc/os-release", "/usr/lib/os-release"};
constexpr STRING::Hot NAMED = "PRETTY_NAME=", QUOTES = "\"'", APART = ", ";
constexpr STRING::Hot SIGNED[] = {"USER", "LOGNAME"};

auto called() -> String {
  for (const STRING::Hot file : FILES) {
    IO::STREAMS::Input in(file);
    for (String line; std::getline(in, line);) {
      if (!line.starts_with(NAMED)) continue;
      const String value = line.substr(String(NAMED).size());
      const Whole first = value.find_first_not_of(QUOTES);
      if (first == String::npos) return {};
      return value.substr(first, value.find_last_not_of(QUOTES) - first + 1);
    }
  }
  return {};
}
}  // namespace
}  // namespace LAUNCHER::COPIED

auto LAUNCHER::COPIED::GET::system() -> String {
  const String name = called();
  utsname kernel = {};
  if (uname(&kernel) != 0) return name;
  return (name.empty() ? String(kernel.sysname) : name) + APART +
         kernel.release + APART + kernel.machine;
}

auto LAUNCHER::COPIED::brief(const String &folder) -> String { return folder; }

auto LAUNCHER::COPIED::account() -> String {
  for (const STRING::Hot name : SIGNED)
    if (const Char *said = std::getenv(name); said && *said) return said;
  return {};
}
#endif
