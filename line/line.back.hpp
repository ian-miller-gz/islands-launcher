// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::LINE {
constexpr STRING::Hot SAFE = "1.0.4";
constexpr STRING::Hot ROLLBACK = "rollback";
constexpr STRING::Hot PREVIOUS = ".previous";
constexpr STRING::Hot MOVING = ".moving";

constexpr STRING::Hot RESTING = "back.islands.waiting";
constexpr STRING::Hot MAKING = "back.islands.preparing";

inline STORE::Offer former = {.repository = SEAT, .leaf = ITEM};

void retreat();

namespace RETURN {
void refresh();
auto click(const String &id) -> Flag;
}  // namespace RETURN

namespace INSTALLER {
auto version() -> String;
}  // namespace INSTALLER

namespace GET {
auto before() -> String;
auto recorded(const String &file) -> String;
auto returns() -> const Vector<STORE::Step> &;
auto returnable() -> Flag;
auto stranded(const String &version) -> Vector<String>;
}  // namespace GET
}  // namespace LAUNCHER::LINE
