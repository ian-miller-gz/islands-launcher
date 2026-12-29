// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <logger.hpp>

#include <common/disk.hpp>

#include "../cartridge.hpp"
#include "uninstall.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::UNINSTALL {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/uninstall";
constexpr Char DOT = '.';

auto there(const fs::path &path) -> Flag {
  std::error_code slip;
  return fs::exists(fs::symlink_status(path, slip));
}

auto berth(const String &leaf) -> fs::path {
  Whole at = 1;
  while (there(grave() / (leaf + DOT + std::to_string(at)))) at += 1;
  return grave() / (leaf + DOT + std::to_string(at));
}

auto locked(const fs::path &folder) -> Flag {
  std::error_code slip;
  if (!IO::DISK::writable(folder.parent_path().string())) return true;
  return !fs::is_symlink(folder, slip) && !IO::DISK::writable(folder.string());
}

auto moved(const fs::path &from, const fs::path &into) -> Flag {
  if (!there(from)) return true;
  std::error_code slip;
  fs::rename(from, into, slip);
  if (slip)
    LOGGER::get(CATEGORY).error(
      "%s is not moved to %s: %s", from.string().c_str(), into.string().c_str(),
      slip.message().c_str());
  return !slip;
}
}  // namespace
}  // namespace LAUNCHER::UNINSTALL

auto LAUNCHER::UNINSTALL::grave() -> fs::path {
  return fs::path(STORE::GET::stage()) / GONE;
}

auto LAUNCHER::UNINSTALL::GET::denied(const String &leaf) -> Flag {
  const STORE::Offer offer = {.leaf = leaf};
  const fs::path stage = STORE::GET::stage();
  const fs::path folders[] = {
    STORE::GET::placed(offer), STORE::GET::staging(offer),
    STORE::GET::before(offer), stage / GONE / leaf, stage / BACK::SWAP / leaf};
  return std::ranges::any_of(folders, locked);
}

auto LAUNCHER::UNINSTALL::GET::refused(const String &directory) -> String {
  const Flag own = refusal.told != nullptr && refusal.directory == directory;
  return own ? TEXT::get(refusal.told) : String();
}

void LAUNCHER::UNINSTALL::discard(const fs::path &folder) {
  if (!there(folder)) return;
  std::error_code slip;
  fs::create_directories(grave(), slip);
  if (moved(folder, berth(folder.filename().string()))) due = true;
}

auto LAUNCHER::UNINSTALL::bury(const String &leaf) -> Status {
  const STORE::Offer offer = {.leaf = leaf};
  const fs::path staged = STORE::GET::staging(offer);
  std::error_code slip;
  fs::create_directories(grave(), slip);
  const fs::path aside = berth(leaf);
  if (!moved(staged, aside)) return 1;
  if (!moved(STORE::GET::placed(offer), berth(leaf))) {
    moved(aside, staged);
    return 1;
  }
  moved(STORE::GET::before(offer), berth(leaf));
  due = true;
  LOGGER::get(CATEGORY).info("%s: uninstalled", leaf.c_str());
  return 0;
}
