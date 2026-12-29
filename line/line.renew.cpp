// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <csignal>

#include "../cartridge.hpp"
#include "line.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr STRING::Hot SAME = "up to date";
constexpr STRING::Hot SILENT = "the installer ended and changed nothing";
constexpr Whole REFUSAL = 1;
constexpr Whole WAITS = ISLANDS::SELECT::NONE;

auto unchanged() -> Flag {
  if (!job.joined) return !job.leaving;
  reckon();
  return STORE::GET::newer(QUEUE::GET::item(ITEM)->version, GET::held());
}

auto ended() -> Whole {
  const Report &report = job.report;
  job.settled = report.code == 0 && report.last.starts_with(SAME);
  if (job.settled) return 0;
  if (report.code == 0 && !unchanged()) return WAITS;
  STORE::note(report.last.empty() ? String(SILENT) : report.last);
  return std::max(report.code, REFUSAL);
}

void begin() {
  reckon();
  job.settled = GET::wanted() == GET::held();
  if (job.settled) return;
  job.begun = true;
  QUEUE::bring(ITEM, GET::wanted());
  start();
}
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::INSTALLER::fetch(Offer &) -> Whole {
  if (clearing()) return WAITS;
  if (!job.begun) begin();
  if (job.settled) return 0;
  look();
  if (job.report.ended) return ended();
  return job.loaded || !job.report.ready.empty() ? 0 : WAITS;
}

auto LAUNCHER::LINE::INSTALLER::prepare(Offer &) -> Whole {
  if (job.settled) return 0;
  look();
  if (job.report.ended) return ended();
  if (job.report.ready.empty()) return WAITS;
  QUEUE::bring(ITEM, job.report.ready);
  return 0;
}

auto LAUNCHER::LINE::INSTALLER::rest(Offer &) -> Whole {
  return RUNS::GET::standing() == 0 ? 0 : WAITS;
}

auto LAUNCHER::LINE::INSTALLER::leave(Offer &) -> Whole {
  if (job.settled) return 0;
  look();
  if (job.report.ended) return ended();
  if (job.joined || job.leaving || RUNS::GET::standing() != 0) return WAITS;
  if (job.share < SWAP || BEAMS::GET::sliding()) return WAITS;
  job.leaving = true;
  BEAMS::keep();
  KEPT::flush();
  std::raise(SIGTERM);
  return WAITS;
}
