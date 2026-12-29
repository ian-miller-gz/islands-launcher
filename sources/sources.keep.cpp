// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

using LAUNCHER::SOURCES::Source;

namespace LAUNCHER::SOURCES::CARD {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;

auto follow(const Source &draft) -> String {
  namespace SOURCES = LAUNCHER::SOURCES;
  if (const String reason = LINE::GET::barred(draft.leaf); !reason.empty())
    return reason;
  Source source = draft;
  source.branch = SOURCES::marked;
  const String kept = SOURCES::keep(source);
  if (kept != SOURCES::KEPT) return kept;
  LINE::take(source.leaf, source.branch);
  std::erase(SOURCES::found, source.branch);
  SOURCES::marked.clear();
  return kept;
}

auto known(const Source &draft) -> String {
  const Flag bare = LAUNCHER::SOURCES::marked.empty();
  return bare ? String(STORE::LISTED) : follow(draft);
}

auto added(const Source &draft) -> String {
  namespace SOURCES = LAUNCHER::SOURCES;
  if (LINE::GET::itself(draft.leaf)) return known(draft);
  if (STORE::offers.empty()) STORE::load();
  const String row = STORE::keep(draft.repository);
  if (row == STORE::LISTED) return known(draft);
  if (row != STORE::ADDED) return row;
  ADVANCED::enter(draft.leaf);
  return SOURCES::marked.empty() ? row : follow(draft);
}
}  // namespace
}  // namespace LAUNCHER::SOURCES::CARD

void LAUNCHER::SOURCES::CARD::find() {
  if (SOURCES::GET::finding() || !SOURCES::GET::findable()) return;
  marked.clear();
  SOURCES::find(draft());
}

void LAUNCHER::SOURCES::CARD::add() {
  noted = added(draft());
  if (noted == EMPTY) GUI::edit(SETTINGS::document, IDS::SOURCE::ORIGIN);
}

void LAUNCHER::SOURCES::CARD::remove() {
  if (SOURCES::GET::source(leaf, marked) == nullptr) return;
  noted = LINE::GET::barred(leaf);
  if (!noted.empty()) return;
  const Flag followed = LINE::GET::line(leaf) == marked;
  SOURCES::drop(leaf, marked);
  marked.clear();
  if (followed) LINE::take(leaf, {});
}
