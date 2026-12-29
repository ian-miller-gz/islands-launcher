// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::QUEUE {
constexpr STRING::Hot CATEGORY = "~/launcher/queue";

inline Flag owned = false;
inline Vector<String> pressed;
inline Flag placed = false;

auto kept() -> Vector<Item>;
void keep();
void own();
void tidy();

void turn();

auto hindered(const Item &item) -> Flag;

auto find(const String &leaf) -> Item *;
void erase(const String &leaf);
}  // namespace LAUNCHER::QUEUE
