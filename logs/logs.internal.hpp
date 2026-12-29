// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

namespace LAUNCHER::LOGS {
struct Seat {
  Float x = 0, y = 0, w = 0;
};

inline std::array<Whole, SLOTS> nodes;

auto known(Whole process) -> Tab *;
void turn(Whole process);
auto viewed(const Tab &tab) -> Flag;
void side();

auto numbered(const Run &run) -> Whole;

auto take(Text &text, const String &path) -> Flag;
void cut(Text &text, Whole columns);

void look(Tab &tab);

void scroll(Tab &tab);
void stand(Tab &tab);
void press();

auto strip() -> Float;
void head(const Tab &tab, Float rule);

namespace GET {
auto current() -> Tab *;
auto drawn(const Text &text, const Row &row) -> String;
auto places(const Vector<Float> &wanted, Float room) -> Vector<Seat>;
}  // namespace GET
}  // namespace LAUNCHER::LOGS
