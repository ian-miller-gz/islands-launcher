// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "back.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::BACK {
namespace {
auto leaves(const fs::path &folder) -> Vector<String> {
  Vector<String> found;
  std::error_code slip;
  for (const auto &at : fs::directory_iterator(folder, slip))
    found.push_back(at.path().filename().string());
  return found;
}

void mend(const Seats &seats) {
  std::error_code slip;
  if (!fs::exists(seats.home, slip))
    moved(seats.swap, seats.home);
  else if (!fs::exists(seats.kept, slip))
    moved(seats.swap, seats.kept);
  else
    fs::remove_all(seats.swap, slip);
}

void rescue(const String &leaf) {
  const Seats at = seats(leaf);
  std::error_code slip;
  if (fs::exists(at.home, slip) || fs::exists(at.swap, slip)) return;
  if (read(at.kept).whole && read(STORE::GET::staging({.leaf = leaf})).whole)
    moved(at.kept, at.home);
}

void recall(const String &leaf) {
  const Seats at = seats(leaf);
  const Bundle own = read(at.home), kept = read(at.kept);
  if (GET::left(leaf) == own.release) forget(leaf);
  if (!own.whole || !kept.whole || !GET::left(leaf).empty()) return;
  if (STORE::GET::newer(kept.release, own.release))
    KEPT::set(LEFT + leaf, kept.release);
}
}  // namespace
}  // namespace LAUNCHER::BACK

auto LAUNCHER::BACK::exchange(const Seats &seats) -> Status {
  std::error_code slip;
  fs::create_directories(seats.swap.parent_path(), slip);
  if (!moved(seats.home, seats.swap)) return 1;
  if (!moved(seats.kept, seats.home)) return moved(seats.swap, seats.home), 1;
  if (moved(seats.swap, seats.kept)) return 0;
  moved(seats.home, seats.kept);
  moved(seats.swap, seats.home);
  return 1;
}

void LAUNCHER::BACK::settle() {
  const fs::path stage = STORE::GET::stage();
  for (const String &leaf : leaves(stage / SWAP)) mend(seats(leaf));
  for (const String &leaf : leaves(stage / STORE::BEFORE)) {
    rescue(leaf);
    recall(leaf);
  }
}
