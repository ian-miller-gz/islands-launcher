// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cartridge/instances.hpp>
#include <common/constants.hpp>
#include <common/platform/paths.hpp>
#include <cstdlib>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::LINE::INSTALLER {
namespace {
auto valued(STRING::Hot name) -> String {
  const Char *value = std::getenv(name);
  return value == nullptr ? String() : String(value);
}

auto own() -> INSTANCES::Instance {
  for (const INSTANCES::Instance &found : INSTANCES::list())
    if (found.process == COMMON::PLATFORM::identity()) return found;
  return {};
}
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::beside(STRING::Hot suffix) -> fs::path {
  const fs::path home = fs::path(COMMON::HOME) / "";
  return home.parent_path().string() + suffix;
}

void LAUNCHER::LINE::INSTALLER::restore() {
  const String former = valued(FORMER);
  if (former.empty()) return;
  const INSTANCES::Instance self = own();
  for (const STRING::Hot name : TEMPORARY)
    COMMON::PLATFORM::assign(name, former);
  if (self.process != 0) INSTANCES::enter(self.name, self.bundle);
}
