// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cartridge/browse.hpp>
#include <filesystem>
#include <logger.hpp>

#include "../cartridge.hpp"
#include "copied.internal.hpp"

namespace LAUNCHER::COPIED {
namespace {
constexpr STRING::Hot CATEGORY = "~/launcher/copied";
constexpr Char RETURNED = '\r';

struct Said {
  Whole process = 0;
  Float when = 0;
  STRING::Hot key = nullptr;
};

Said copied, refused;
Float taken = -BARRED;

auto still(const Said &said, Whole process) -> Flag {
  return said.process == process && CLOCK::GET::elapsed() - said.when < SAID;
}

auto folder(const String &file) -> String {
  const std::filesystem::path path = file.empty() ? LOGGER::GET::path() : file;
  return std::filesystem::absolute(path).parent_path().string();
}

auto plain(String text) -> String {
  std::erase_if(text, [](Char letter) {
    return letter == RETURNED || static_cast<unsigned char>(letter) >= TAILED;
  });
  return text;
}

auto arrived(const String &text) -> Flag {
  return plain(from()) == plain(text);
}

void take() { copy(LOGS::GET::shown()->process); }

void reveal() {
  const Float now = CLOCK::GET::elapsed();
  if (now - taken < BARRED) return;
  taken = now;
  open(LOGS::GET::shown()->process);
}

constexpr Click CLICKS[] = {
  {LOGS::IDS::COPYLOG, take}, {LOGS::IDS::OPENFOLDER, reveal}};
}  // namespace
}  // namespace LAUNCHER::COPIED

void LAUNCHER::COPIED::copy(Whole process) {
  const auto at = std::ranges::find(LOGS::tabs, process, &LOGS::Tab::process);
  if (at == LOGS::tabs.end()) return;
  LOGS::Tab tab = *at;
  LOGS::read(tab);
  const String text = GET::text(tab);
  into(text);
  copied = {
    .process = process,
    .when = CLOCK::GET::elapsed(),
    .key = arrived(text) ? "copied.done" : "copied.failed"};
}

void LAUNCHER::COPIED::open(Whole process) {
  const auto at = std::ranges::find(LOGS::tabs, process, &LOGS::Tab::process);
  if (at == LOGS::tabs.end()) return;
  refused = {};
  const Status status = CARTRIDGE::reveal(folder(at->path).c_str());
  if (status == 0) return;
  refused = {.process = process, .when = CLOCK::GET::elapsed()};
  LOGGER::get(CATEGORY).warn(
    "Folder of the logs not opened: %s.", CARTRIDGE::BROWSE::REFUSALS[status]);
}

void LAUNCHER::COPIED::refresh() {
  const LOGS::Tab *tab = LOGS::GET::shown();
  if (tab == nullptr) return;
  const STRING::Hot copy =
    still(copied, tab->process) ? copied.key : "copied.act";
  const STRING::Hot open =
    still(refused, tab->process) ? "copied.refused" : "copied.folder";
  GUI::set(LOGS::document, LOGS::IDS::COPYLOG, GUI::Text{TEXT::get(copy)});
  GUI::set(LOGS::document, LOGS::IDS::OPENFOLDER, GUI::Text{TEXT::get(open)});
  show(LOGS::document, LOGS::IDS::COPYLOG, true);
  show(LOGS::document, LOGS::IDS::OPENFOLDER, true);
}

auto LAUNCHER::COPIED::click(const String &id) -> Flag {
  return LOGS::GET::shown() != nullptr && pressed(CLICKS, id);
}
