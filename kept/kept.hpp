// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::KEPT {
constexpr STRING::Hot PATH = "configs/launcher.yaml";

constexpr STRING::Hot ON = "true", OFF = "false";

struct Setting {
  STRING::Hot key;
  Vector<STRING::Hot> values;
  STRING::Hot standard;
};

void read();

auto set(const String &key, const String &value) -> Status;

void drop(const String &key);

void clear(const String &beginning);

auto flush() -> Status;

void poll();

namespace GET {
auto absent(const String &key) -> Flag;
auto value(const String &key) -> String;
auto held(const String &key) -> String;
auto on(const String &key) -> Flag;
auto keys(const String &beginning) -> Vector<String>;
auto settings() -> const Vector<Setting> &;
}  // namespace GET
}  // namespace LAUNCHER::KEPT
