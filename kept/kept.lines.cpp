// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "kept.internal.hpp"

namespace LAUNCHER::KEPT {
namespace {
constexpr Char COMMENT = '#';
constexpr Char BREAK = '\n';
constexpr STRING::Hot RETURN = "\r\n";
constexpr STRING::Hot COLON = ": ";

auto ending(const String &line) -> String {
  return line.ends_with(RETURN) ? String(RETURN) : String(1, BREAK);
}

auto keyed(const String &line, const String &key) -> Flag {
  String own, value;
  return pair(line, own, value) && own == key;
}

void add(Vector<String> &lines, const String &line) {
  if (!lines.empty() && !lines.back().ends_with(BREAK)) lines.back() += BREAK;
  lines.push_back(line + BREAK);
}
}  // namespace
}  // namespace LAUNCHER::KEPT

auto LAUNCHER::KEPT::parted(const String &text) -> Vector<String> {
  Vector<String> lines;
  for (Whole from = 0; from < text.size();) {
    const auto end = text.find(BREAK, from);
    const Whole past = end == String::npos ? text.size() : end + 1;
    lines.push_back(text.substr(from, past - from));
    from = past;
  }
  return lines;
}

auto LAUNCHER::KEPT::joined(const Vector<String> &lines) -> String {
  String text;
  for (const String &line : lines) text += line;
  return text;
}

auto LAUNCHER::KEPT::pair(const String &line, String &key, String &value)
  -> Flag {
  return !line.starts_with(COMMENT) && STRING::pair(line, key, value) &&
         !key.empty();
}

auto LAUNCHER::KEPT::placed(const Vector<String> &lines, const String &key)
  -> Whole {
  for (Whole at = lines.size(); at > 0; at -= 1)
    if (keyed(lines[at - 1], key)) return at - 1;
  return ISLANDS::SELECT::NONE;
}

void LAUNCHER::KEPT::lay(Vector<String> &lines, const Change &change) {
  const auto same = [&](const String &line) { return keyed(line, change.key); };
  if (change.value.empty()) {
    std::erase_if(lines, same);
    return;
  }
  const Whole last = placed(lines, change.key);
  const String line = change.key + COLON + change.value;
  if (last == ISLANDS::SELECT::NONE) return add(lines, line);
  String key, value;
  if (pair(lines[last], key, value) && value == change.value) return;
  lines[last] = line + ending(lines[last]);
  const auto held = lines.begin() + static_cast<std::ptrdiff_t>(last);
  lines.erase(std::remove_if(lines.begin(), held, same), held);
}
