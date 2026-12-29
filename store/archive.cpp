// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include "../cartridge.hpp"
#include "archive.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::STORE::ARCHIVE {
namespace {
constexpr STRING::Hot BARE = "empty zip archive";

auto laid(const fs::path &file, const String &bytes, const Entry &entry)
  -> Flag {
  std::error_code slip;
  fs::create_directories(file.parent_path(), slip);
  IO::STREAMS::Output out(file, std::ios::binary | std::ios::trunc);
  if (!out) return false;
  out.write(
    bytes.data() + entry.data, static_cast<std::streamsize>(entry.size));
  return out.good();
}
}  // namespace
}  // namespace LAUNCHER::STORE::ARCHIVE

auto LAUNCHER::STORE::ARCHIVE::unpack(
  const String &bytes, const String &into, String &error) -> Flag {
  Whole files = 0;
  for (Whole at = 0; begins(bytes, at);) {
    Entry found;
    error = read(bytes, at, found);
    if (!error.empty()) return false;
    at = found.data + found.size;
    if (found.name.ends_with(SLASH)) continue;
    files += 1;
    if (laid(fs::path(into) / found.name, bytes, found)) continue;
    error = UNWRITTEN + found.name;
    return false;
  }
  if (files == 0) error = BARE;
  return files != 0;
}
