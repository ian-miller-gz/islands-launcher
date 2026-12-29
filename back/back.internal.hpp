// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <filesystem>

namespace LAUNCHER::BACK {
struct Seats {
  std::filesystem::path home, kept, swap;
};

struct Bundle {
  String release, engine;
  Flag whole = false;
};

struct Refusal {
  String directory;
  STRING::Hot told = nullptr;
};
inline Refusal refusal;

auto seats(const String &leaf) -> Seats;
auto read(const std::filesystem::path &folder) -> Bundle;
void lapse();

auto moved(const std::filesystem::path &from, const std::filesystem::path &into)
  -> Flag;

auto exchange(const Seats &seats) -> Status;
}  // namespace LAUNCHER::BACK
