// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <filesystem>

namespace LAUNCHER::UNINSTALL {
inline Flag due = true;

struct Refusal {
  String directory;
  STRING::Hot told = nullptr;
};
inline Refusal refusal;

auto grave() -> std::filesystem::path;

auto bury(const String &leaf) -> Status;

void sweep();
}  // namespace LAUNCHER::UNINSTALL
