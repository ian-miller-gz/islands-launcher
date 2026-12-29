// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::TIPS {
constexpr STRING::Hot SIDE = "launcher";
constexpr Whole WRAP = 48;

struct Tip {
  STRING::Hot page, control;
  STRING::Hot text = nullptr;
  auto (*chosen)(const String &control) -> STRING::Hot = nullptr;
  auto (*keyed)() -> Flag = nullptr;
  Flag bank = false;
};

void refresh();

namespace GET {
auto line(const String &page, const String &control) -> String;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::TIPS
