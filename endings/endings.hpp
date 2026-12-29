// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::ENDINGS {
struct Standing {
  STRING::Hot text, mark;
  Flag logged = false;
  STRING::Hot act = nullptr;
  void (*run)(Whole process) = nullptr;
  Flag clears = false;
};

void stop(Whole process);

void end(Whole process);

namespace GET {
auto standing(const Run &run) -> const Standing *;

auto standing(const String &directory) -> const Standing *;

auto offered(const Run &run) -> Flag;
auto barred(const Run &run) -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::ENDINGS
