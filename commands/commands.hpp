// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::COMMANDS {
auto table() -> const Vector<SHELL::Command> &;

namespace GET {
auto ground() -> const Vector<SHELL::Command> &;
auto nodes() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::COMMANDS
