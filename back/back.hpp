// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::BACK {
constexpr STRING::Hot SWAP = "swap";
constexpr STRING::Hot KEEPS = "previous";
constexpr STRING::Hot LEFT = "left.";

void ask(const String &directory);

auto turn(const String &directory) -> Status;

void settle();

void poll();

void forget(const String &leaf);

namespace GET {
auto version(const String &directory) -> String;
auto offered(const String &directory) -> String;
auto barred(const String &directory) -> String;
auto left(const String &leaf) -> String;
auto refused(const String &directory) -> String;
}  // namespace GET
}  // namespace LAUNCHER::BACK
