// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

using LAUNCHER::SOURCES::Source;

namespace LAUNCHER::SOURCES::CARD {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot NEW = "source.add", OF = "source.of";
constexpr Float WIDE = 632;

constexpr TEXT::Label LABELS[] = {{IDS::SOURCE::WARNING, "source.note"},
                                  {IDS::SOURCE::CAPTION, "source.address"},
                                  {IDS::SOURCE::FIND, "source.find"},
                                  {IDS::SOURCE::DROP, "source.remove"},
                                  {IDS::SOURCE::ADD, "source.act"},
                                  {IDS::SOURCE::CLOSE, "source.close"}};

String address;

void write(STRING::Hot id, const String &text, Float room) {
  GUI::set(
    document, id, GUI::Text{LAUNCHER::GET::fitted(document, id, text, room)});
}

void follow(const Source &draft) {
  namespace SOURCES = LAUNCHER::SOURCES;
  const Flag strange =
    !SOURCES::found.empty() && draft.repository != SOURCES::sought.repository;
  if (draft.repository == address && !strange) return;
  address = draft.repository;
  SOURCES::found.clear();
  SOURCES::marked.clear();
  if (!SOURCES::GET::finding()) SOURCES::noted.clear();
}

auto titled() -> String {
  const String &program = GET::program();
  if (program.empty()) return TEXT::get(NEW);
  for (const ADVANCED::Row &row : ADVANCED::rows)
    if (row.leaf == program) return TEXT::fill(OF, row.name);
  return TEXT::fill(OF, program);
}

auto told() -> String {
  namespace SOURCES = LAUNCHER::SOURCES;
  if (SOURCES::noted == SOURCES::FOUND)
    return TEXT::fill(SOURCES::FOUND, SOURCES::found.size());
  if (!SOURCES::noted.empty()) return TEXT::get(SOURCES::noted);
  if (const Source *source = SOURCES::GET::source(leaf, SOURCES::marked))
    return source->repository;
  return SOURCES::GET::findable() ? String() : TEXT::get(SOURCES::ELSEWHERE);
}
}  // namespace
}  // namespace LAUNCHER::SOURCES::CARD

void LAUNCHER::SOURCES::CARD::refresh() {
  if (!GET::standing()) return;
  const Source source = draft();
  leaf = source.leaf;
  follow(source);
  TEXT::lay(document, LABELS);
  write(IDS::SOURCE::TITLE, titled(), WIDE);
  list();
  const Flag idle = SOURCES::GET::findable() && !SOURCES::GET::finding();
  GUI::set(
    document, IDS::SOURCE::FIND,
    GUI::Style{idle ? STYLES::PLACE : STYLES::STILL});
  GUI::set(
    document, IDS::SOURCE::SIDE, GUI::Text{TEXT::get(local ? LOCAL : REMOTE)});
  show(
    document, IDS::SOURCE::DROP, SOURCES::GET::source(leaf, marked) != nullptr);
  write(IDS::SOURCE::STATE, told(), WIDE);
}
