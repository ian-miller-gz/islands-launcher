// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE::ARCHIVE {
constexpr Char SLASH = '/';

struct Entry {
  String name;
  Whole data = 0;
  Whole size = 0;
};

auto begins(const String &bytes, Whole at) -> Flag;

auto read(const String &bytes, Whole at, Entry &found) -> String;
}  // namespace LAUNCHER::STORE::ARCHIVE
