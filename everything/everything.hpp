// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::EVERYTHING {
void press();
auto click(const String &id) -> Flag;
void poll();
void refresh();

namespace GET {
auto count() -> Whole;
auto restarts() -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::EVERYTHING
