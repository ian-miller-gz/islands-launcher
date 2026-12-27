// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

/// @brief The shell that a store job runs in, and everything it starts: closed
/// together, so nothing the launcher began goes on after it.
namespace LAUNCHER::STORE::WORK {
void open(SHELL::OS::Process &shell);

/// @brief Ends the shell and all it started, and waits for them.
/// @return whether they ended as asked, without being cut off
auto close(SHELL::OS::Process &shell) -> Flag;
}  // namespace LAUNCHER::STORE::WORK

/// @brief What a compile broken off leaves behind, so the next goes on from it.
namespace LAUNCHER::STORE::STAGE {
constexpr STRING::Hot SCRIPT = "sh cartridges/.core/launcher/assets/stage.sh ";

/// @brief The command that succeeds when the staged clone can be compiled
/// further: the release and the tools are the ones it was broken off with.
auto kept(const Offer &offer) -> String;
auto build(const Offer &offer) -> String;

/// @brief Whether a compile was broken off here, in good order or not.
auto marked(const Offer &offer) -> Flag;
void keep(const Offer &offer);
}  // namespace LAUNCHER::STORE::STAGE

namespace LAUNCHER::STORE {
/// @brief Ends the job underway as the launcher closes; a compile is kept.
void close();

/// @brief Ends the probe underway.
void desist();
}  // namespace LAUNCHER::STORE
