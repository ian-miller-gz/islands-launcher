// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::PICTURES {
enum Kind { LOGO, PREVIEW };

struct Picture {
  String atlas;
  GUI::Extent own;
};

void create();

void poll();

auto get(const Entry &entry, Kind kind) -> const Picture &;

namespace GET {
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::PICTURES
