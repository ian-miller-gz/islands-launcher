// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common.hpp>
#include <common/disk.hpp>
#include <filesystem>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "kept.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::KEPT {
namespace {
namespace DISK = IO::DISK;

constexpr Whole MOST = Whole{1} << 20;

Flag logged = false;

struct Draft {
  Flag whole = false;
  String before;
  Vector<String> lines;
};

auto file() -> String { return (fs::path(COMMON::STATE) / PATH).string(); }

auto drafted() -> Draft {
  Vector<Byte> bytes;
  const DISK::Answer answer = DISK::read(file(), bytes, MOST);
  Draft draft = {
    .whole = answer == DISK::DONE || answer == DISK::ABSENT,
    .before = String(bytes.begin(), bytes.end())};
  draft.lines = parted(draft.before);
  for (const Change &change : changes) lay(draft.lines, change);
  return draft;
}

auto settled(const Draft &draft) -> Status {
  lines = draft.lines;
  changes.clear();
  refused = logged = false;
  return 0;
}

auto failed(STRING::Hot complaint) -> Status {
  refused = true;
  if (!logged) LOGGER::get(CATEGORY).error(complaint, file().c_str());
  logged = true;
  return 1;
}

auto written(const Draft &draft, DISK::Beside &beside) -> Flag {
  const String text = joined(draft.lines);
  DISK::add(beside, Vector<Byte>(text.begin(), text.end()));
  return DISK::done(beside, true) == DISK::DONE;
}
}  // namespace
}  // namespace LAUNCHER::KEPT

void LAUNCHER::KEPT::read() {
  const Draft draft = drafted();
  if (draft.whole)
    lines = draft.lines;
  else
    failed("%s cannot be read.");
}

auto LAUNCHER::KEPT::flush() -> Status {
  if (changes.empty()) return 0;
  const Draft seen = drafted();
  if (seen.whole && joined(seen.lines) == seen.before) return settled(seen);
  const String path = DISK::followed(file());
  DISK::ready(fs::path(path).parent_path().string());
  DISK::Beside beside = DISK::begin(path);
  const Draft draft = drafted();
  if (!draft.whole) {
    DISK::drop(beside);
    return failed("%s cannot be read.");
  }
  if (!written(draft, beside))
    return failed("%s cannot be written; its changes wait.");
  return settled(draft);
}

void LAUNCHER::KEPT::poll() {
  if (!changes.empty() && !refused) flush();
}
