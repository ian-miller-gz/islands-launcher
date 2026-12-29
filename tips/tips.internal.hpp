// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

namespace LAUNCHER::TIPS {
auto table() -> std::span<const Tip>;

auto found(const String &page, const String &control) -> const Tip *;

namespace CHOSEN {
auto launched(const String &control) -> STRING::Hot;
auto logged(const String &control) -> STRING::Hot;
auto acted(const String &control) -> STRING::Hot;
auto stored(const String &control) -> STRING::Hot;
auto drawn(const String &control) -> STRING::Hot;
auto enters() -> Flag;
}  // namespace CHOSEN

void hang(GUI::Handle document);

namespace WINDOWS {
void refresh();
auto document() -> GUI::Handle;
}  // namespace WINDOWS
}  // namespace LAUNCHER::TIPS
