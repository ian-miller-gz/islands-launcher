// SPDX-License-Identifier: AGPL-3.0-or-later
#include <logger.hpp>

#include "../cartridge.hpp"
#include "uninstall.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::UNINSTALL {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/uninstall";

using Clock = std::chrono::steady_clock;

struct Piece {
  Whole files = 0;
  Clock::time_point end = Clock::now() + SPAN;
};

auto over(const Piece &piece) -> Flag {
  if (piece.files == 0) return false;
  return piece.files == SLICE || Clock::now() >= piece.end;
}

auto folder(const fs::path &path) -> Flag {
  std::error_code slip;
  return fs::is_directory(fs::symlink_status(path, slip));
}

void clear(const fs::path &from, Piece &piece) {
  std::error_code slip, kept;
  fs::directory_iterator at(from, slip);
  for (; !over(piece) && at != fs::directory_iterator(); at.increment(slip)) {
    if (folder(at->path())) clear(at->path(), piece);
    if (!over(piece) && fs::remove(at->path(), kept)) piece.files += 1;
  }
}
}  // namespace
}  // namespace LAUNCHER::UNINSTALL

void LAUNCHER::UNINSTALL::sweep() {
  if (!due) return;
  Piece piece;
  clear(grave(), piece);
  if (piece.files > 0) return;
  due = false;
  std::error_code slip;
  const Flag empty = fs::is_empty(grave(), slip);
  if (slip || empty) return;
  LOGGER::get(CATEGORY).warn(
    "%s is not empty: the system refuses to delete what is left",
    grave().string().c_str());
}
