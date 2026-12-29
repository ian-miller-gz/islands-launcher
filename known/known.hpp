// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::KNOWN {
constexpr Float FRESH = 60;
constexpr STRING::Hot SCRATCH = "known";

enum class Answer { NONE, SERVED, ABSENT, FOREIGN };

void read();

void refresh(Flag forced);

void poll();

void ask(const String &leaf);

void drop(const String &leaf);

auto wait(STORE::Offer &offer) -> Whole;

void rest();

void take(STORE::Offer &offer, Answer answer, const String &folder);

void keep();

void tell();
auto click(const String &id) -> Flag;

namespace GET {
auto asking() -> Flag;
auto barred(const String &leaf = {}) -> String;
auto offline() -> Flag;
auto checked() -> const String &;
auto line() -> String;
}  // namespace GET
}  // namespace LAUNCHER::KNOWN
