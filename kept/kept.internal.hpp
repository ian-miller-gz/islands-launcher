// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::KEPT {
constexpr STRING::Hot CATEGORY = "~/launcher/kept";

struct Change {
  String key;
  String value;
};

inline Vector<String> lines;
inline Vector<Change> changes;
inline Flag refused = false;

auto parted(const String &text) -> Vector<String>;
auto joined(const Vector<String> &lines) -> String;

auto pair(const String &line, String &key, String &value) -> Flag;

auto placed(const Vector<String> &lines, const String &key) -> Whole;

void lay(Vector<String> &lines, const Change &change);
}  // namespace LAUNCHER::KEPT
