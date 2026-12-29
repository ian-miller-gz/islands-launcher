// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::LIBRARY::REMOVAL {
void refresh(const Entry &entry, const Place &place);
void run();
auto told(const Entry &entry) -> String;
auto reach(const Entry &entry) -> Float;
}  // namespace LAUNCHER::LIBRARY::REMOVAL
