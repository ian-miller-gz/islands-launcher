// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::STORE {
constexpr STRING::Hot REACHING = "store.reaching";
constexpr STRING::Hot UNREACHED = "store.unanswered";
constexpr STRING::Hot REFUSED = "store.refused";
constexpr STRING::Hot ELSEWHERE = "store.elsewhere";
constexpr STRING::Hot FAILED = "store.failed";

constexpr STRING::Hot ASKING = "store.step.asking";
constexpr STRING::Hot FETCHING = "store.step.fetching";
constexpr STRING::Hot CHECKING = "store.step.checking";
constexpr STRING::Hot COMPILING = "store.step.compiling";
constexpr STRING::Hot PLACING = "store.step.placing";
}  // namespace LAUNCHER::STORE

namespace LAUNCHER::STORE::FAULT {
constexpr STRING::Hot NETWORK = "failed.network";
constexpr STRING::Hot ABSENT = "failed.absent";
constexpr STRING::Hot DAMAGED = "failed.damaged";
constexpr STRING::Hot DISK = "failed.disk";
constexpr STRING::Hot REFUSED = "failed.refused";
constexpr STRING::Hot COMPILE = "failed.compile";
constexpr STRING::Hot FILES = "failed.files";
constexpr STRING::Hot TWICE = "failed.twice";
constexpr STRING::Hot ISLANDS = "failed.islands";
}  // namespace LAUNCHER::STORE::FAULT
