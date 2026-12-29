// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <iterator>

#include "../cartridge.hpp"

namespace LAUNCHER::LOGS {
namespace {
constexpr STRING::Hot COPY = "copied.act", FOLDER = "copied.folder";
constexpr STRING::Hot CLOSE = "menu.close";
constexpr STRING::Hot OWN[] = {IDS::HEADRULE,   IDS::LOGHEAD, IDS::COPYLOG,
                               IDS::OPENFOLDER, IDS::LINES,   IDS::FOLLOW};

template <void (*RUN)(Whole process)>
void with(const String &subject) {
  RUN(STRING::number<Whole>(subject));
}

auto found(const String &subject) -> const Tab * {
  const auto process = STRING::number<Whole>(subject);
  const auto at = std::ranges::find(tabs, process, &Tab::process);
  return at == tabs.end() ? nullptr : &*at;
}

auto subject(const String &node) -> String {
  const Tab *tab = GET::tab(node);
  if (std::ranges::find(OWN, node) != std::end(OWN)) tab = GET::shown();
  return tab == nullptr ? String() : std::to_string(tab->process);
}

auto held() -> String {
  for (Whole slot = 0; slot < SLOTS; slot += 1)
    if (const Tab *tab = GET::tab(cell(IDS::TAB, slot));
        tab != nullptr && tab == GET::shown())
      return cell(IDS::TAB, slot);
  return {};
}

auto name(const String &subject) -> String {
  const Tab *tab = found(subject);
  return tab == nullptr ? String() : LAUNCHER::GET::plain(GET::called(*tab));
}

void ending(const Run &run, Vector<MENU::Act> &acts) {
  const auto *standing = ENDINGS::GET::standing(run);
  if (standing == nullptr) return;
  if (standing->run == ENDINGS::stop)
    acts.push_back(
      {.text = TEXT::get(TEXT::RUNS::STOP), .run = with<ENDINGS::stop>});
  if (standing->run != RUNS::again) return;
  acts.push_back(
    {.text = TEXT::get(TEXT::RUNS::AGAIN),
     .bar = TEXT::shown(LIBRARY::GET::barred(RUNS::GET::source(run))),
     .run = with<RUNS::again>});
}

auto acts(const String &subject) -> Vector<MENU::Act> {
  const Tab *tab = found(subject);
  if (tab == nullptr) return {};
  Vector<MENU::Act> offered = {
    {.text = TEXT::get(COPY), .run = with<COPIED::copy>},
    {.text = TEXT::get(FOLDER), .run = with<COPIED::open>}};
  if (const Run *run = RUNS::GET::run(tab->process)) ending(*run, offered);
  offered.push_back(
    {.text = TEXT::get(CLOSE),
     .bar = tab->finished ? String() : GET::standing(*tab),
     .parted = true,
     .run = with<close>});
  return offered;
}
}  // namespace

constinit const MENU::Source OFFERS = {
  .page = PAGES::LOGS,
  .subject = subject,
  .held = held,
  .name = name,
  .acts = acts,
  .choose = show};
}  // namespace LAUNCHER::LOGS
