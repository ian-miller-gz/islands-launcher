// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <csignal>

#include "../cartridge.hpp"
#include "line.internal.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::LINE {
namespace {
constexpr Whole REFUSAL = 1;
constexpr Whole WAITS = ISLANDS::SELECT::NONE;

auto seated(Offer &offer) -> Whole {
  const Whole status = INSTALLER::wait(offer);
  if (status == WAITS) return status;
  const String own = INSTALLER::version();
  const Flag safe = own == SAFE || STORE::GET::newer(own, SAFE);
  offer.fault = safe ? String() : String(STORE::FAULT::NETWORK);
  return safe ? 0 : REFUSAL;
}

auto failed() -> Whole {
  const INSTALLER::Report report = INSTALLER::job.report;
  INSTALLER::job = {};
  STORE::note(report.last);
  return std::max(report.code, REFUSAL);
}

auto made(Offer &) -> Whole {
  INSTALLER::Job &job = INSTALLER::job;
  if (INSTALLER::clearing()) return WAITS;
  if (!job.begun) INSTALLER::start();
  job.begun = true;
  INSTALLER::look();
  if (job.report.ended) return failed();
  return job.report.ready.empty() ? WAITS : 0;
}

auto left(Offer &) -> Whole {
  INSTALLER::Job &job = INSTALLER::job;
  INSTALLER::look();
  if (job.report.ended) return failed();
  if (job.leaving) return WAITS;
  job.leaving = true;
  skipped = GET::recorded(RECORD);
  write();
  KEPT::flush();
  std::raise(SIGTERM);
  return WAITS;
}
}  // namespace
}  // namespace LAUNCHER::LINE

auto LAUNCHER::LINE::GET::returnable() -> Flag {
  return !STORE::GET::running() && !QUEUE::GET::underway(ITEM);
}

auto LAUNCHER::LINE::GET::returns() -> const Vector<STORE::Step> & {
  static const Vector<STORE::Step> walk = {
    {RESTING, STORE::quiet, STORE::ended, INSTALLER::rest},
    {STORE::ASKING, STORE::quiet, STORE::ended, seated, STORE::FAULT::NETWORK},
    {MAKING, STORE::quiet, STORE::ended, made, STORE::FAULT::ISLANDS},
    {EXCHANGING, STORE::quiet, STORE::ended, left, STORE::FAULT::ISLANDS}};
  return walk;
}
