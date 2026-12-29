// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::SETUP {
constexpr Whole BOXES = 6;

auto controls(const String &directory) -> Vector<Control> &;

void tick(const String &directory, Whole box);

void settle();

void refresh();
}  // namespace LAUNCHER::SETUP
