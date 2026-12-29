// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include <cartridge.hpp>

#include "../cartridge.hpp"
#include "catalog.internal.hpp"

namespace fs = std::filesystem;

static auto stated(const CARTRIDGE::Manifest &manifest, STRING::Hot key)
  -> String {
  const auto found = manifest.keys.find(key);
  return found == manifest.keys.end() ? String() : found->second;
}

void LAUNCHER::identify(Entry &entry) {
  const CARTRIDGE::Manifest manifest =
    CARTRIDGE::MANIFEST::read(entry.directory);
  if (!manifest.name.empty()) entry.name = manifest.name;
  entry.summary = ::stated(manifest, "summary");
  entry.release = ::stated(manifest, "release");
  std::error_code ec;
  entry.built =
    !manifest.entry.empty() &&
    fs::exists(CARTRIDGE::MANIFEST::entry(entry.directory, manifest), ec);
}

static auto manifested(const fs::path &directory) -> Flag {
  std::error_code ec;
  return fs::exists(directory / LAUNCHER::MANIFEST, ec);
}

static auto leads(const fs::path &directory) -> Flag {
  if (::manifested(directory)) return true;
  std::error_code ec;
  for (const auto &at : fs::directory_iterator(directory, ec)) {
    if (!at.is_directory()) continue;
    if (at.path().filename().string().starts_with('.')) continue;
    if (::leads(at.path())) return true;
  }
  return false;
}

static void parted(Vector<LAUNCHER::Entry> &rows) {
  Vector<String> names;
  for (const LAUNCHER::Entry &row : rows) names.push_back(row.name);
  for (LAUNCHER::Entry &row : rows)
    if (std::count(names.begin(), names.end(), row.name) > 1)
      row.name = fs::path(row.directory).filename().string();
}

auto LAUNCHER::list(const String &directory, Whole depth) -> Vector<Entry> {
  Vector<Entry> rows;
  std::error_code ec;
  for (const auto &at : fs::directory_iterator(directory, ec)) {
    if (!at.is_directory()) continue;
    if (at.path().filename().string().starts_with('.')) continue;
    Entry entry{
      .name = at.path().filename().string(),
      .directory = at.path().string(),
      .depth = depth};
    entry.bundle = ::manifested(at.path());
    if (!entry.bundle && !::leads(at.path())) continue;
    if (entry.bundle) identify(entry);
    rows.push_back(std::move(entry));
  }
  ::parted(rows);
  std::sort(rows.begin(), rows.end(), ordered);
  if (!rows.empty()) rows.back().last = true;
  return rows;
}
