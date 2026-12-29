// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

using LAUNCHER::STORE::Offer;

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot DONE = "[reach] done";

SHELL::OS::Process shell;
Whole at = ISLANDS::SELECT::NONE;
String tip;
Float sought = -KNOWN::FRESH;

auto pending() -> Whole {
  for (Whole row = 0; row < offers.size(); row += 1)
    if (offers[row].reaching) return row;
  return ISLANDS::SELECT::NONE;
}

void answered(Offer &offer, KNOWN::Answer answer) {
  offer.reaching = false;
  if (answer != KNOWN::Answer::SERVED) sought = -KNOWN::FRESH;
  KNOWN::take(offer, answer, GET::staging(offer));
  KNOWN::keep();
}

auto command(const Offer &offer) -> String {
  namespace STORE = LAUNCHER::STORE;
  return STORE::GET::probe(offer) + " && (" + STORE::GET::staged(offer) + ")" +
         QUIET + "; echo \"" + DONE + " $?\"";
}

void open(Whole row) {
  WORK::open(shell);
  if (!SHELL::OS::PROCESS::running(shell))
    return answered(offers[row], KNOWN::Answer::NONE);
  at = row;
  tip.clear();
  SHELL::OS::PROCESS::feed(shell, command(offers[row]));
}

auto code() -> Whole {
  const String head = String(DONE) + " ";
  for (const String &line : SHELL::OS::PROCESS::harvest(shell)) {
    if (line.starts_with(head))
      return STRING::number<Whole>(line.substr(head.size()));
    if (line.find(STORE::REF) != String::npos)
      tip = line.substr(0, line.find(' '));
  }
  return ISLANDS::SELECT::NONE;
}

void close(Whole status) {
  WORK::leave(shell, {});
  const Whole row = at;
  at = ISLANDS::SELECT::NONE;
  if (row >= offers.size()) return;
  if (status == 0) offers[row].tip = tip;
  answered(
    offers[row], status == 0 ? KNOWN::Answer::SERVED : KNOWN::Answer::ABSENT);
}
}  // namespace
}  // namespace LAUNCHER::STORE

void LAUNCHER::STORE::desist() {
  WORK::leave(shell, {});
  at = ISLANDS::SELECT::NONE;
}

void LAUNCHER::STORE::seek() {
  const Float now = CLOCK::GET::elapsed();
  if (now - sought < KNOWN::FRESH) return;
  sought = now;
  for (const Offer &offer : offers)
    if (GET::probed(offer)) KNOWN::ask(offer.leaf);
}

void LAUNCHER::STORE::reach() {
  if (at == ISLANDS::SELECT::NONE) {
    const Whole row = pending();
    if (row != ISLANDS::SELECT::NONE) open(row);
    return;
  }
  if (!SHELL::OS::PROCESS::running(shell)) return close(1);
  const Whole status = code();
  if (status != ISLANDS::SELECT::NONE) close(status);
}
