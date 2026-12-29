// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::TEXT::RUNS {
constexpr STRING::Hot STARTING = "runs.starting";
constexpr STRING::Hot RUNNING = "runs.running";
constexpr STRING::Hot CLOSING = "runs.closing";
constexpr STRING::Hot STUCK = "runs.stuck";
constexpr STRING::Hot FELL = "runs.fell";
constexpr STRING::Hot CLOSED = "runs.closed";
constexpr STRING::Hot LOG = "runs.log";
constexpr STRING::Hot STOP = "runs.stop";
constexpr STRING::Hot END = "runs.end";
constexpr STRING::Hot AGAIN = "runs.again";
}  // namespace LAUNCHER::TEXT::RUNS

namespace LAUNCHER::TEXT::BARRED {
constexpr STRING::Hot RUNNING = "barred.running";
constexpr STRING::Hot BUSY = "barred.busy";
constexpr STRING::Hot ISLANDS = "barred.islands";
constexpr STRING::Hot UNBUILT = "barred.unbuilt";
}  // namespace LAUNCHER::TEXT::BARRED
