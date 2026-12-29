// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"

namespace fs = std::filesystem;

static auto subtree(const Vector<LAUNCHER::Entry> &rows, Whole entry) -> Whole {
  const Whole depth = rows[entry].depth;
  Whole end = entry + 1;
  while (end < rows.size() && rows[end].depth > depth) end += 1;
  return end;
}

void LAUNCHER::toggle(Vector<Entry> &rows, Whole entry) {
  Entry &row = rows[entry];
  const Whole end = ::subtree(rows, entry);
  row.open = !row.open;
  if (!row.open) {
    rows.erase(rows.begin() + entry + 1, rows.begin() + end);
    return;
  }
  const Vector<Entry> children = list(row.directory, row.depth + 1);
  rows.insert(rows.begin() + entry + 1, children.begin(), children.end());
}

void LAUNCHER::toggle(Whole entry) { toggle(entries, entry); }

void LAUNCHER::choose(Whole entry) {
  if (entry >= entries.size() || !entries[entry].bundle) return;
  if (chosen == entries[entry].directory) return;
  chosen = entries[entry].directory;
}

auto LAUNCHER::GET::picked() -> Whole {
  if (chosen.empty()) return ISLANDS::SELECT::NONE;
  for (Whole at = 0; at < entries.size(); at += 1)
    if (entries[at].directory == chosen) return at;
  return ISLANDS::SELECT::NONE;
}

auto LAUNCHER::GET::leaf(const String &directory) -> String {
  const fs::path folder = directory;
  if (folder.parent_path() != fs::path(STORE::GET::home())) return {};
  return folder.filename().string();
}

auto LAUNCHER::GET::named(const String &directory) -> String {
  const auto found = std::ranges::find(entries, directory, &Entry::directory);
  return plain(found == entries.end() ? leaf(directory) : found->name);
}
