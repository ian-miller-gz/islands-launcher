// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <chrono>
#include <filesystem>

namespace LAUNCHER::UNINSTALL {
constexpr STRING::Hot GONE = "removed";
constexpr Whole SLICE = 256;
constexpr std::chrono::milliseconds SPAN{4};

void ask(const String &directory);

void poll();

void discard(const std::filesystem::path &folder);

namespace GET {
auto offered(const String &directory) -> Flag;
auto barred(const String &directory) -> String;
auto told(const String &directory) -> String;
auto refused(const String &directory) -> String;
auto denied(const String &leaf) -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::UNINSTALL
