// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

namespace LAUNCHER::LIBRARY {
namespace LISTING {
void refresh();
auto entry(const String &id) -> Whole;
auto row() -> String;
}  // namespace LISTING

namespace LINEWORK {
void refresh();
}  // namespace LINEWORK

namespace PANEL {
void refresh();
}  // namespace PANEL

namespace SUMMARY {
auto write(const Entry &entry) -> Whole;
}  // namespace SUMMARY

namespace STRIP {
constexpr Float AIR = 8;

struct Drawn {
  Whole process = 0;
  void (*act)(Whole process) = nullptr;
};
inline std::array<Drawn, ROWS> drawn;

struct Shape {
  Vector<Whole> order;
  Rows rows;
  Flag named = false;
  Flag split = false;
};
auto shape(const Entry &entry) -> Shape;
auto told(const Run &run, Flag named, Whole letters = String::npos) -> String;

void refresh(const Shape &shape, const Place &place);
void lay(Whole at, Float high);
auto reach() -> Float;
void log(Whole row);
void act(Whole row);
void clear(Whole row);
void open(const Run &run);
void mark(const String &id, STRING::Hot style);
}  // namespace STRIP

namespace UPDATE {
void refresh(const Entry &entry);
void run();
auto told(const Entry &entry) -> String;
auto offered(const Entry &entry) -> String;
}  // namespace UPDATE
}  // namespace LAUNCHER::LIBRARY
