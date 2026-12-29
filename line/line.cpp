// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common.hpp>
#include <filesystem>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot RECORDED = "channel";

auto file() -> String {
  const fs::path path = fs::path(COMMON::STATE) / LAUNCHER::LINE::PATH;
  std::error_code slip;
  fs::create_directories(path.parent_path(), slip);
  return path.string();
}

auto stated(const String &path, STRING::Hot wanted) -> String {
  IO::STREAMS::Input in(path);
  String line, key, value, found;
  while (std::getline(in, line))
    if (STRING::pair(LAUNCHER::GET::bare(line), key, value) && key == wanted)
      found = value;
  return found;
}

auto chosen(const String &path) -> String {
  for (const String &line :
       {KEPT::GET::value(KEY), stated(path, KEY), stated(RECORD, RECORDED)})
    if (!line.empty()) return line;
  return STABLE;
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::placed(const String &name) -> Whole {
  for (Whole at = 0; at < std::size(LINES); at += 1)
    if (name == LINES[at]) return at;
  return ISLANDS::SELECT::NONE;
}

void LAUNCHER::LINE::read() {
  const String path = file();
  skipped = stated(path, SKIPPED);
  followed = chosen(path);
  if (!SOURCES::GET::taken(LAUNCHER, followed)) followed = STABLE;
  load();
  reckon();
  INSTALLER::restore();
}

void LAUNCHER::LINE::write() {
  IO::STREAMS::Output out(file());
  if (!out) return;
  out << KEY << ": " << followed << "\n";
  if (!skipped.empty()) out << SKIPPED << ": " << skipped << "\n";
}
