// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include <cartridge.hpp>
#include <common/constants.hpp>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::LINE {
namespace {
constexpr STRING::Hot VERSION = "version";
constexpr STRING::Hot NEEDED = "islands";
constexpr STRING::Hot SIGNED = "INSTALLER_VERSION=";
constexpr STRING::Hot MARKED = "$InstallerVersion = ";
constexpr STRING::Hot NUMBER = "0123456789.";

auto beside() -> fs::path {
  fs::path own = fs::path(COMMON::HOME).lexically_normal();
  if (own.filename().empty()) own = own.parent_path();
  return own += PREVIOUS;
}

auto numbered(const String &line) -> String {
  const auto first = line.find_first_of(NUMBER);
  if (first == String::npos) return {};
  return line.substr(first, line.find_first_not_of(NUMBER, first) - first);
}

auto needed(const Entry &entry) -> String {
  const CARTRIDGE::Manifest manifest =
    CARTRIDGE::MANIFEST::read(entry.directory);
  const auto found = manifest.keys.find(NEEDED);
  return found == manifest.keys.end() ? String() : found->second;
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::INSTALLER::version() -> String {
  IO::STREAMS::Input in(SEATED);
  String line;
  while (std::getline(in, line))
    if (line.starts_with(SIGNED) || line.starts_with(MARKED))
      return numbered(line);
  return {};
}

auto LAUNCHER::LINE::GET::recorded(const String &file) -> String {
  IO::STREAMS::Input in(file);
  String line, key, value;
  while (std::getline(in, line))
    if (STRING::pair(line, key, value) && key == VERSION) return value;
  return {};
}

auto LAUNCHER::LINE::GET::before() -> String {
  if (EDITION::GET::limited() || !installed()) return {};
  static const fs::path kept = beside();
  std::error_code slip;
  if (fs::exists(kept / MOVING, slip)) return {};
  const String version = recorded((kept / RECORD).string());
  return version == recorded(RECORD) ? String() : version;
}

auto LAUNCHER::LINE::GET::stranded(const String &version) -> Vector<String> {
  Vector<String> names;
  for (const Entry &entry : entries)
    if (entry.bundle && STORE::GET::newer(needed(entry), version))
      names.push_back(entry.name);
  return names;
}
