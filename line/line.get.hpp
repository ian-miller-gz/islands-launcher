// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::LINE {
namespace INSTALLER {
auto wait(STORE::Offer &offer) -> Whole;
}  // namespace INSTALLER

namespace GET {
auto placed(const String &name) -> Whole;
auto cloned() -> Flag;
auto installed() -> Flag;
auto steps() -> const Vector<STORE::Step> &;
auto checking() -> Flag;
auto wanted() -> String;
auto held() -> String;
auto update() -> Flag;
auto stands() -> Flag;
auto carried(const String &version) -> Flag;
auto renewals() -> const Vector<STORE::Step> &;
auto joined() -> const Vector<STORE::Step> &;
auto renewing() -> Flag;
auto begun() -> Flag;
auto stoppable() -> Flag;
auto resumed() -> Flag;
auto share() -> Float;
auto amount() -> STORE::ASSET::Amount;
auto cells() -> STORE::Cells;
auto verdict() -> STORE::Verdict;
auto awaited() -> String;
auto told() -> String;
auto barred() -> String;
auto barred(const String &leaf) -> String;
auto note() -> String;
auto own() -> String;
auto line(const String &leaf) -> String;
auto chosen(const String &leaf) -> String;
auto itself(const String &leaf) -> Flag;
auto lines(const String &leaf) -> Vector<String>;
auto called(const String &line) -> String;
auto tip(const String &leaf) -> String;
auto origin() -> String;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::LINE
