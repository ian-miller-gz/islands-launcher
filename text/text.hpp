// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <format>
#include <span>

namespace LAUNCHER::TEXT {
constexpr STRING::Hot FILE = "launcher.text";
constexpr STRING::Hot BLANK = "{}";

enum class Kind { NONE, NAME, TOOLTIP, NOTICE, QUESTION, ROW, KEY };

struct Label {
  STRING::Hot node, text;
};

auto open(STRING::Hot assets) -> Status;

auto get(const String &key) -> String;

auto fill(const String &key, const Vector<String> &parts) -> String;
template <typename... Parts>
auto fill(const String &key, const Parts &...parts) -> String {
  return fill(key, Vector<String>{std::format("{}", parts)...});
}

auto shown(const String &state) -> String;

void lay(GUI::Handle document, std::span<const Label> labels);

namespace GET {
auto held(const String &key) -> Flag;
auto kind(const String &key) -> Kind;
auto keys(Kind kind) -> Vector<String>;
}  // namespace GET
}  // namespace LAUNCHER::TEXT
