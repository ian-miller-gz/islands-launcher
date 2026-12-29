// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::LIBRARY::RETURN {
void refresh(const Entry &entry);
void run();
auto told(const Entry &entry) -> String;
}  // namespace LAUNCHER::LIBRARY::RETURN
