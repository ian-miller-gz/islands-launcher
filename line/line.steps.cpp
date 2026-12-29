// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace LAUNCHER::LINE::INSTALLER {
namespace {
constexpr STORE::Step FETCHES = {
  STORE::FETCHING, STORE::quiet, STORE::ended, fetch, STORE::FAULT::ISLANDS};
constexpr STORE::Step CHECKS = {
  STORE::CHECKING, STORE::quiet, STORE::ended, prepare, STORE::FAULT::ISLANDS};
constexpr STORE::Step LEAVES = {
  EXCHANGING, STORE::quiet, STORE::ended, leave, STORE::FAULT::ISLANDS};
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

auto LAUNCHER::LINE::GET::renewals() -> const Vector<STORE::Step>& {
  static const Vector<STORE::Step> walk = {
    {WAITING, STORE::quiet, STORE::ended, INSTALLER::rest},
    {STORE::ASKING, STORE::quiet, STORE::ended, INSTALLER::wait,
     STORE::FAULT::NETWORK},
    INSTALLER::FETCHES,
    INSTALLER::CHECKS,
    INSTALLER::LEAVES};
  return walk;
}

auto LAUNCHER::LINE::GET::joined() -> const Vector<STORE::Step>& {
  static const Vector<STORE::Step> walk = {
    INSTALLER::FETCHES, INSTALLER::CHECKS, INSTALLER::LEAVES};
  return walk;
}

auto LAUNCHER::LINE::GET::renewing() -> Flag {
  if (!STORE::GET::running()) return false;
  return STORE::GET::walking(renewals()) || STORE::GET::walking(joined()) ||
         STORE::GET::walking(returns());
}

void LAUNCHER::LINE::renew() {
  INSTALLER::job = {};
  STORE::run(offer, GET::renewals());
}
