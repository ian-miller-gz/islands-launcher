// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <logger.hpp>

#include "../cartridge.hpp"

namespace LAUNCHER::STORE {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/store";
constexpr Whole REFUSAL = 1;

Offer *subject = nullptr;
const Vector<Step> *walk = nullptr;
Whole at = 0;

void rest() {
  COMMAND::leave({});
  ASSET::rest();
  KNOWN::rest();
  installing = ISLANDS::SELECT::NONE;
  subject = nullptr;
  walk = nullptr;
  settle();
}

void sank(Offer &offer, Whole code) {
  const Step &step = (*walk)[at];
  if (COMMAND::lines.empty())
    note(std::format("{} ended with {}", step.key, code));
  fail(offer, step.fault, COMMAND::lines);
  rest();
}

void open(Offer &offer) {
  const Step &step = (*walk)[at];
  LOGGER::get(CATEGORY).debug("%s: %s", offer.leaf.c_str(), step.key);
  COMMAND::begin(step.call(offer));
}
}  // namespace
}  // namespace LAUNCHER::STORE

void LAUNCHER::STORE::run(Offer &offer, const Vector<Step> &steps) {
  if (subject != nullptr || steps.empty()) return;
  offer.fault.clear();
  subject = &offer;
  walk = &steps;
  at = 0;
  open(offer);
}

void LAUNCHER::STORE::poll() {
  WORK::poll();
  if (subject == nullptr) return;
  Offer &offer = *subject;
  const Step &step = (*walk)[at];
  const Whole status = step.wait ? step.wait(offer) : COMMAND::wait();
  if (status == ISLANDS::SELECT::NONE) return;
  if (status || !step.held(offer))
    return sank(offer, status ? status : REFUSAL);
  at += 1;
  return at < walk->size() ? open(offer) : rest();
}

void LAUNCHER::STORE::leave() {
  if (subject == nullptr) return;
  COMMAND::leave(GET::staging(*subject));
  rest();
}

void LAUNCHER::STORE::close() {
  leave();
  desist();
  WORK::close();
}

auto LAUNCHER::STORE::GET::running() -> Flag { return subject != nullptr; }

auto LAUNCHER::STORE::GET::step() -> String {
  return walk == nullptr ? String() : String((*walk)[at].key);
}

auto LAUNCHER::STORE::GET::walking(const Vector<Step> &steps) -> Flag {
  return walk == &steps;
}
