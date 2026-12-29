// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE {
enum class Act { NONE, INSTALL, UPDATE, CANCEL, RETRY, UNINSTALL };

struct Verdict {
  Act act = Act::NONE;
  Flag live = false;
  STRING::Hot style = STYLES::MUTED;
  String text;
};

namespace GET {
auto verdict(const String &leaf) -> Verdict;
auto said(Act act) -> String;
auto listed(const String &leaf) -> Whole;
auto newer(const String &one, const String &two) -> Flag;
auto called(Whole row) -> String;
}  // namespace GET
}  // namespace LAUNCHER::STORE
