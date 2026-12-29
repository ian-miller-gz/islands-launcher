// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::TEXT {
constexpr STRING::Hot CATEGORY = "~/launcher/text";

struct Entry {
  Kind kind = Kind::NONE;
  String text;
};

struct Catalogue {
  Map<String, Entry> entries;
  Vector<String> keys;
};

inline Catalogue catalogue;

void enter(const String &line, Whole number);
}  // namespace LAUNCHER::TEXT
