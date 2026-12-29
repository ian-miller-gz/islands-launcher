// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::ADVANCED {
inline String noted;

void follow();

void mark();

void choose(Whole at);

struct Breadth {
  Float list = 0, part = 0;
};

void list();
void part(const Row &row);

namespace MENU {
constexpr Whole ENTRIES = 1 + std::size(LINE::LINES) + LINE::NAMED;

void turn();
void fold();
void choose(Whole at);
void refresh(const Row &row);
auto stands() -> Flag;
auto offered(const Row &row) -> Vector<String>;
auto present(const Row &row) -> Whole;
void name(const Row &row);
void entries(const Row &row);
}  // namespace MENU

namespace CORES {
auto owns(const Row &row) -> Flag;
void launch();
void stop();
void refresh(const Row &row);
auto told(const Row &row) -> String;
}  // namespace CORES

namespace GET {
auto breadth() -> const Breadth &;
}  // namespace GET
}  // namespace LAUNCHER::ADVANCED
