// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::QUEUE {
enum class State { WAITING, WORKING, PARKED, FAILED };

struct Item {
  String leaf;
  String version;
  State state = State::WAITING;
  Whole tries = 0;
  String reason;
};

constexpr Whole TRIES = 2;

inline Vector<Item> items;

void read();

void add(const String &leaf);

void cancel(const String &leaf);

void poll();

void close();

void bring(const String &leaf, const String &version);
void finish(const String &leaf);

namespace GET {
auto item(const String &leaf) -> const Item *;
auto place(const String &leaf) -> Whole;
auto underway(const String &leaf) -> Flag;
auto stoppable(const String &leaf) -> Flag;
auto placing(const String &leaf) -> Flag;
auto told(const String &leaf) -> String;
auto share(const String &leaf) -> Float;
}  // namespace GET
}  // namespace LAUNCHER::QUEUE
