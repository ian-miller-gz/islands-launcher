// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <filesystem>
#include <fstream>

#include "../cartridge.hpp"
#include "logs.internal.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr Char BREAK = '\n';

void drop(Text &text, Whole count) {
  text.bytes.erase(0, count);
  text.left += count;
  std::erase_if(text.rows, [&](const Row &row) { return row.from < count; });
  for (Row &row : text.rows) row.from -= count;
}

void trim(Text &text, Flag torn) {
  const Whole held = text.bytes.size();
  const Whole over = held > MOST ? held - MOST : 0;
  if (over == 0 && !torn) return;
  const Whole at = text.bytes.find(BREAK, over);
  drop(text, at == String::npos ? over : at + 1);
}

void skip(Text &text, Whole to) {
  text.bytes.clear();
  text.rows.clear();
  text.opening.clear();
  text.left = text.read = to;
}

void append(Text &text, std::ifstream &file, Whole count) {
  const Whole held = text.bytes.size();
  text.bytes.resize(held + count);
  file.seekg(static_cast<std::streamoff>(text.read));
  file.read(text.bytes.data() + held, static_cast<std::streamsize>(count));
  const auto came = static_cast<Whole>(file.gcount());
  text.bytes.resize(held + came);
  text.read += came;
  text.fresh = true;
}

void begin(Text &text, std::ifstream &file) {
  if (text.left == 0 || !text.opening.empty()) return;
  text.opening.resize(std::min(OPENING, text.read));
  file.clear();
  file.seekg(0);
  file.read(
    text.opening.data(), static_cast<std::streamsize>(text.opening.size()));
  text.opening.resize(static_cast<Whole>(file.gcount()));
}
}  // namespace
}  // namespace LAUNCHER::LOGS

auto LAUNCHER::LOGS::take(Text &text, const String &path) -> Flag {
  std::ifstream file(
    std::filesystem::path(path), std::ios::binary | std::ios::ate);
  const std::streamoff end = file ? std::streamoff(file.tellg()) : -1;
  if (end < 0) return false;
  const auto size = static_cast<Whole>(end);
  if (size == text.read) return true;
  if (size < text.read) skip(text, 0);
  const Flag torn = size - text.read > MOST;
  if (torn) skip(text, size - MOST);
  append(text, file, size - text.read);
  trim(text, torn);
  begin(text, file);
  return true;
}

void LAUNCHER::LOGS::read(Tab &tab) {
  const Run *run = RUNS::GET::run(tab.process);
  if (tab.finished || run == nullptr) return;
  if (tab.stage == Stage::STARTING && !RUNS::GET::wrote(*run)) return;
  take(tab.text, tab.path);
}
