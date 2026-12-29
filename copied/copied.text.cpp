// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <common/constants.hpp>
#include <ctime>

#include "../cartridge.hpp"
#include "copied.internal.hpp"

namespace LAUNCHER::COPIED {
namespace {
constexpr Char BREAK = '\n', NOTHING = '\0';
constexpr STRING::Hot MOMENT = "%Y-%m-%d %H:%M", MISSING = "logs.missing";
constexpr Whole REACH = 2 * LONGEST;
constexpr Whole KILO = 1024, WIDE = 32;

auto moment() -> String {
  const std::time_t now = std::time(nullptr);
  Char line[WIDE];
  return {line, std::strftime(line, WIDE, MOMENT, std::localtime(&now))};
}

auto versions() -> String {
  Entry own = {.directory = LINE::SEAT};
  identify(own);
  return TEXT::fill("copied.versions", ENGINE::VERSION, own.release);
}

auto head(const LOGS::Tab &tab) -> String {
  const String file = tab.path.empty() ? TEXT::get(MISSING) : tab.path;
  String lines;
  for (const String &line :
       {TEXT::fill(
          "copied.program", LOGS::GET::named(tab), LOGS::GET::standing(tab)),
        versions(), GET::system(), TEXT::fill("copied.file", file, moment())})
    if (!line.empty()) lines += line + BREAK;
  return lines;
}

auto beginning(const String &log) -> String {
  return log.substr(0, log.rfind(BREAK, OPENING - 1) + 1);
}

auto ending(const String &log, Whole most) -> String {
  if (log.size() <= most) return log;
  Whole at = log.size() - most;
  const Whole line = log.find(BREAK, at - 1);
  if (line != String::npos && line + 1 < log.size())
    return log.substr(line + 1);
  while (at < log.size() && (log[at] & MARKED) == TAILED) at += 1;
  return log.substr(at);
}

auto left(Whole bytes) -> String {
  return TEXT::fill("copied.cut", std::max<Whole>(bytes / KILO, 1)) + BREAK;
}
}  // namespace
}  // namespace LAUNCHER::COPIED

auto LAUNCHER::COPIED::GET::text(const LOGS::Tab &tab) -> String {
  const LOGS::Text &held = tab.text;
  const String near = ending(held.bytes, REACH);
  const Whole far = held.left + held.bytes.size() - near.size();
  String text = cleaned(head(tab)), log = cleaned(near);
  std::erase(log, NOTHING);
  if (log.empty()) return text;
  text += BREAK;
  if (far == 0 && text.size() + log.size() <= LONGEST) return text + log;
  const String first =
    cleaned(beginning(held.left == 0 ? held.bytes : held.opening));
  const Whole all = far + log.size();
  text += first;
  const String last = ending(log, LONGEST - text.size() - left(all).size());
  return text + left(all - first.size() - last.size()) + last;
}
