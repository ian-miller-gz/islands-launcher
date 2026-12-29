// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::CARDS {
void write(const String &up);
}  // namespace LAUNCHER::CARDS

namespace LAUNCHER::CARDS::QUESTIONS {
auto click(const String &id) -> Flag;

void refresh();
}  // namespace LAUNCHER::CARDS::QUESTIONS
