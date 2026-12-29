// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "uninstall.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::UNINSTALL {
namespace {
constexpr STRING::Hot STAYS = "uninstall.stays", OWN = "uninstall.stays.";
constexpr STRING::Hot SOURCE = "uninstall.barred.source";
constexpr STRING::Hot HELD = "uninstall.refused", DENIED = "uninstall.denied";

auto stands(const String &directory) -> Flag {
  return GET::offered(directory) && GET::barred(directory).empty();
}

auto cloned(const fs::path &folder) -> Flag {
  std::error_code slip;
  return fs::exists(folder / LINE::CLONE, slip);
}

auto stays(const String &leaf) -> String {
  const String own = OWN + leaf;
  return TEXT::get(TEXT::GET::held(own) ? own : String(STAYS));
}

void forget(const String &directory, const String &leaf) {
  LINE::mark(leaf, {});
  BACK::forget(leaf);
  for (const Run &run : LAUNCHER::runs)
    if (RUNS::GET::within(run, directory)) RUNS::clear(run.process);
  for (STORE::Offer &offer : STORE::offers) {
    if (offer.leaf != leaf) continue;
    offer.state = {};
    offer.fault.clear();
    STORE::installed(offer);
  }
  QUEUE::cancel(leaf);
}

void take(const String &directory) {
  if (!stands(directory)) return;
  const String leaf = LAUNCHER::GET::leaf(directory);
  if (bury(leaf) != 0) {
    refusal = {directory, GET::denied(leaf) ? DENIED : HELD};
    PAGES::open(PAGES::LIBRARY, leaf);
    return;
  }
  refusal = {};
  forget(directory, leaf);
  LAUNCHER::scan();
}
}  // namespace
}  // namespace LAUNCHER::UNINSTALL

void LAUNCHER::UNINSTALL::ask(const String &directory) {
  if (!stands(directory)) return;
  const String name = LAUNCHER::GET::named(directory);
  CARDS::ask(
    {.subject = directory,
     .title = CARDS::titled("uninstall.ask", name),
     .line = stays(LAUNCHER::GET::leaf(directory)),
     .act = TEXT::fill("uninstall.act", name),
     .keep = TEXT::fill("uninstall.keep", name),
     .taken = take,
     .stands = stands});
}

void LAUNCHER::UNINSTALL::poll() {
  if (refusal.directory != chosen) refusal = {};
  sweep();
}

auto LAUNCHER::UNINSTALL::GET::offered(const String &directory) -> Flag {
  if (EDITION::GET::limited() || LAUNCHER::GET::leaf(directory).empty())
    return false;
  const auto found = std::ranges::find(entries, directory, &Entry::directory);
  return found != entries.end() && found->bundle;
}

auto LAUNCHER::UNINSTALL::GET::barred(const String &directory) -> String {
  const String busy = BACK::GET::barred(directory);
  if (!busy.empty()) return busy;
  static const Flag source = cloned(fs::path(STORE::GET::home()).parent_path());
  return source && !cloned(directory) ? String(SOURCE) : String();
}

auto LAUNCHER::UNINSTALL::GET::told(const String &directory) -> String {
  const String key = offered(directory) ? barred(directory) : String();
  if (key != TEXT::BARRED::RUNNING) return TEXT::shown(key);
  return TEXT::fill(key, LAUNCHER::GET::named(directory));
}
