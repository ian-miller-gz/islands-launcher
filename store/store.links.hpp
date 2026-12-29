// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE {
constexpr STRING::Hot EMPTY = "source.empty";
constexpr STRING::Hot LISTED = "source.listed";
constexpr STRING::Hot ADDED = "source.added";
constexpr STRING::Hot UNSEATED = "source.unseated";
constexpr STRING::Hot FORGOTTEN = "advanced.forgotten";
constexpr STRING::Hot STAYS = "advanced.stays";

void link(const Vector<String> &links);

auto forget(const String &leaf) -> STRING::Hot;
}  // namespace LAUNCHER::STORE
