// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::COPIED {
constexpr STRING::Hot PARTING = "/\\";
constexpr Whole MARKED = 0xc0, TAILED = 0x80;

struct Sought {
  String run, shown;
  Flag folded = false;
  Flag inner = false;
};

auto joined(const String &text, Whole at) -> Flag;
auto reached(const String &text, Whole at, const Sought &sought) -> Whole;

auto cleaned(const String &text) -> String;

auto driven(const String &home) -> Flag;

auto brief(const String &folder) -> String;
auto account() -> String;
}  // namespace LAUNCHER::COPIED
