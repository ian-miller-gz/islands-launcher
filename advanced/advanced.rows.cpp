// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>

#include "../cartridge.hpp"
#include "advanced.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::ADVANCED {
namespace {
auto unlisted(const Entry &entry) -> Flag {
  const String leaf = fs::path(entry.directory).filename().string();
  return STORE::GET::listed(leaf) >= STORE::offers.size();
}

auto itself(const Entry &entry) -> Flag {
  return fs::path(entry.directory) == fs::path(LINE::SEAT);
}

auto told(const Entry &entry, Flag core) -> Row {
  return {
    .name = entry.name,
    .directory = entry.directory,
    .release = entry.release,
    .address = entry.directory,
    .built = entry.built,
    .core = core};
}

void launcher() {
  if (!LINE::GET::cloned()) return;
  Entry entry{.name = LINE::LAUNCHER, .directory = LINE::SEAT};
  identify(entry);
  Row row = told(entry, true);
  row.leaf = LINE::LAUNCHER;
  if (const String from = LINE::GET::origin(); !from.empty())
    row.address = from;
  rows.push_back(row);
}

void store() {
  for (const STORE::Offer &offer : STORE::offers)
    rows.push_back(
      {.directory = STORE::GET::placed(offer),
       .address = offer.repository,
       .leaf = offer.leaf,
       .added = offer.linked});
  follow();
}

void folder(const String &directory, Flag core) {
  for (const Entry &entry : LAUNCHER::list(directory, 0))
    if (entry.bundle && (core ? !itself(entry) : unlisted(entry)))
      rows.push_back(told(entry, core));
}
}  // namespace
}  // namespace LAUNCHER::ADVANCED

void LAUNCHER::ADVANCED::follow() {
  for (Row &row : rows) {
    const Whole at = STORE::GET::listed(row.leaf);
    if (row.core || at >= STORE::offers.size()) continue;
    row.name = STORE::GET::called(at);
    row.release = STORE::offers[at].held;
  }
}

void LAUNCHER::ADVANCED::settle() {
  rows.clear();
  if (EDITION::GET::limited()) return;
  launcher();
  store();
  folder(STORE::GET::home(), false);
  folder(CORE, true);
  if (GET::placed() >= rows.size())
    chosen = rows.empty() ? String() : rows.front().directory;
  SETUP::settle();
  mark();
}

auto LAUNCHER::ADVANCED::GET::placed() -> Whole {
  const auto found = std::ranges::find(rows, chosen, &Row::directory);
  if (found == rows.end()) return ISLANDS::SELECT::NONE;
  return static_cast<Whole>(found - rows.begin());
}

auto LAUNCHER::ADVANCED::GET::picked() -> Row {
  const Whole at = placed();
  return at < rows.size() ? rows[at] : Row{};
}
