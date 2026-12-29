// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::KEYS {
struct Door {
  Whole code;
  STRING::Hot page;
  STRING::Hot text;
};

struct Fence {
  STRING::Hot page, node;
};

auto take(GUI::Handle document, const INPUT::KEYS::Event &event) -> Flag;

void refresh();

namespace GET {
auto aside() -> GUI::Handle;
auto reached() -> String;
auto named(const String &control) -> String;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::KEYS
