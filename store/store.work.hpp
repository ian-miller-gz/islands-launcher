// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE::WORK {
void open(SHELL::OS::Process &shell);

void leave(SHELL::OS::Process &shell, const String &folder);

void poll();

void close();

namespace GET {
auto leaving() -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::STORE::WORK

namespace LAUNCHER::STORE::COMMAND {
inline Vector<String> lines;

void begin(const String &command);
auto wait() -> Whole;
void leave(const String &folder);
}  // namespace LAUNCHER::STORE::COMMAND

namespace LAUNCHER::STORE::STAGE {
constexpr STRING::Hot SCRIPT = "sh cartridges/.core/launcher/assets/stage.sh ";

auto kept(const Offer &offer) -> String;
auto build(const Offer &offer) -> String;

auto marked(const Offer &offer) -> Flag;
void keep(const String &folder);
}  // namespace LAUNCHER::STORE::STAGE

namespace LAUNCHER::STORE {
void close();

void desist();
}  // namespace LAUNCHER::STORE
