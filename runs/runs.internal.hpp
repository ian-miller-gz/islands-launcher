// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <filesystem>

#include <cartridge/instances.hpp>

namespace LAUNCHER::RUNS {
auto same(const std::filesystem::path &one, const std::filesystem::path &two)
  -> Flag;

auto known(Whole process) -> Run *;

void survey();
}  // namespace LAUNCHER::RUNS

namespace LAUNCHER::RUNS::PROCESS {
auto end(Whole process) -> Flag;
}  // namespace LAUNCHER::RUNS::PROCESS

namespace LAUNCHER::RUNS::GET {
auto own(const INSTANCES::Instance &found) -> Flag;

auto launcher(const INSTANCES::Instance &found) -> Flag;
}  // namespace LAUNCHER::RUNS::GET
