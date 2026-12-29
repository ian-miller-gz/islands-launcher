// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/platform/paths.hpp>
#include <filesystem>

#include "../cartridge.hpp"

using LAUNCHER::SOURCES::Source;

namespace LAUNCHER::SOURCES::CARD {
namespace {
namespace IDS = LAUNCHER::SETTINGS::IDS;
using LAUNCHER::SETTINGS::document;

constexpr STRING::Hot TILDE = "~";
constexpr STRING::Hot NEST = "~/";

String subject;
STRING::Hot opener = IDS::JOIN;

auto rooted(const String &path) -> Flag {
  return std::filesystem::path(path).is_absolute() || path.starts_with(TILDE);
}

auto expanded(const String &path) -> String {
  const String home = COMMON::PLATFORM::home();
  if (home.empty() || (path != TILDE && !path.starts_with(NEST))) return path;
  return home + path.substr(String(TILDE).size());
}

void seat(const String &text) {
  local = rooted(text);
  GUI::set(document, IDS::SOURCE::ORIGIN, GUI::Text{text});
  GUI::set(
    document, IDS::SOURCE::ORIGIN,
    GUI::Caret{.at = text.size(), .from = text.size()});
  GUI::edit(document, IDS::SOURCE::ORIGIN);
}
}  // namespace
}  // namespace LAUNCHER::SOURCES::CARD

void LAUNCHER::SOURCES::CARD::ask(const String &program, STRING::Hot door) {
  subject = program;
  opener = door;
  marked.clear();
  found.clear();
  noted = SOURCES::GET::finding() ? String(FINDING) : String();
  show(document, IDS::SOURCE::CARD, true);
  seat(program.empty() ? String() : SOURCES::GET::listed(program));
}

auto LAUNCHER::SOURCES::CARD::draft() -> Source {
  Source source = {
    .repository =
      STRING::trim(String(GUI::GET::text(document, IDS::SOURCE::ORIGIN)))};
  if (rooted(source.repository)) local = true;
  if (source.repository.find(STORE::SCHEME) != String::npos) local = false;
  source.local = local;
  if (source.local) source.repository = expanded(source.repository);
  source.leaf = STORE::GET::leaf(source.repository);
  return source;
}

void LAUNCHER::SOURCES::CARD::flip() { local = !local; }

void LAUNCHER::SOURCES::CARD::leave() {
  show(document, IDS::SOURCE::CARD, false);
}

void LAUNCHER::SOURCES::CARD::drop() {
  leave();
  GUI::edit(document, opener, false);
}

auto LAUNCHER::SOURCES::CARD::GET::standing() -> Flag {
  return GUI::GET::visibility(document, IDS::SOURCE::CARD);
}

auto LAUNCHER::SOURCES::CARD::GET::program() -> const String & {
  return subject;
}

auto LAUNCHER::SOURCES::CARD::GET::branches() -> Vector<String> {
  Vector<String> names;
  for (const Source *source : SOURCES::GET::named(leaf))
    names.push_back(source->branch);
  names.insert(names.end(), found.begin(), found.end());
  return names;
}
