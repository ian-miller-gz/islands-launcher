// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"

namespace LAUNCHER::SETUP {
namespace {
constexpr STRING::Hot SHEET = "/settings.yaml";
constexpr STRING::Hot CHECK = "check";
constexpr Char NOTE = '#';

struct Field {
  STRING::Hot key;
  String Control::*text;
};

constexpr Field FIELDS[] = {
  {"label", &Control::label},
  {"summary", &Control::summary},
  {"runs", &Control::runs}};

Map<String, Vector<Control>> kept;

void dress(Control &control, const String &key, const String &value) {
  for (const Field &field : FIELDS)
    if (key == field.key) control.*field.text = value;
}

void vet(const String &directory, Control &control) {
  if (control.runs.empty()) return;
  Entry part{.directory = directory + "/" + control.runs};
  identify(part);
  control.ready = part.built;
}

auto read(const String &directory) -> Vector<Control> {
  Vector<Control> found;
  if (directory.empty()) return found;
  IO::STREAMS::Input in(directory + SHEET);
  String line, key, value;
  while (std::getline(in, line)) {
    const String text = LAUNCHER::GET::bare(line);
    if (text.empty() || text[0] == NOTE) continue;
    if (!STRING::pair(text, key, value)) continue;
    if (key == CHECK && found.size() < BOXES)
      found.push_back({.id = value, .label = value});
    else if (!found.empty())
      dress(found.back(), key, value);
  }
  for (Control &control : found) vet(directory, control);
  return found;
}
}  // namespace
}  // namespace LAUNCHER::SETUP

auto LAUNCHER::GET::bare(const String &line) -> String {
  const auto first = line.find_first_not_of(" \t");
  if (first == String::npos) return {};
  const String text = line.substr(first);
  return text.starts_with("- ") ? text.substr(2) : text;
}

auto LAUNCHER::SETUP::controls(const String &directory) -> Vector<Control> & {
  const auto found = kept.find(directory);
  if (found != kept.end()) return found->second;
  return kept[directory] = read(directory);
}

void LAUNCHER::SETUP::settle() {
  for (auto &[directory, own] : kept) {
    Vector<Control> fresh = read(directory);
    for (Control &control : fresh) {
      const auto before = std::ranges::find(own, control.id, &Control::id);
      control.on = control.ready && before != own.end() && before->on;
    }
    own = std::move(fresh);
  }
}

void LAUNCHER::SETUP::tick(const String &directory, Whole box) {
  Vector<Control> &own = controls(directory);
  if (box >= own.size() || !own[box].ready) return;
  own[box].on = !own[box].on;
}
