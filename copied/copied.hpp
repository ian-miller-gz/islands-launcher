// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::COPIED {
constexpr Whole LONGEST = 60000, OPENING = LOGS::OPENING;
constexpr Float SAID = 2;
constexpr Float BARRED = 0.5f;

void copy(Whole process);
void open(Whole process);

void refresh();
auto click(const String &id) -> Flag;

inline void (*into)(const String &) = INPUT::CLIPBOARD::write;
inline auto (*from)() -> String = INPUT::CLIPBOARD::read;

namespace GET {
auto text(const LOGS::Tab &tab) -> String;
auto hidden(const String &text, const String &home) -> String;
auto hidden(const String &text, const String &account, Flag folded) -> String;
auto system() -> String;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::COPIED
