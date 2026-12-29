// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../cartridge.hpp"
#include "pages.internal.hpp"

namespace LAUNCHER::PAGES {
namespace {
constexpr STRING::Hot MARK = "railmark";
constexpr STRING::Hot RING = "ring";

auto told(const Place &place) -> String {
  return std::format("{},{} {}x{}", place.x, place.y, place.w, place.h);
}

auto stood(GUI::Handle document, const String &id) -> Place {
  const auto at = GUI::GET::origin(document, id.c_str());
  const auto size = GUI::GET::measured(document, id.c_str());
  return {.x = at.x, .y = at.y, .w = size.w, .h = size.h};
}

auto named(GUI::Handle document) -> String {
  for (const Page &page : GET::pages())
    if (*page.document == document) return page.name;
  return document == CARDS::document ? "cards" : "another";
}

void marks(SHELL::Session &session) {
  session.print("mark " + told(stood(RAIL::document, MARK)));
  for (const Page &page : GET::pages()) {
    const String id = String(page.name) + RING;
    if (GUI::GET::visibility(RAIL::document, id.c_str()))
      session.print(
        String("ring ") + page.name + " " + told(stood(RAIL::document, id)));
  }
}
}  // namespace
}  // namespace LAUNCHER::PAGES

void LAUNCHER::PAGES::state(SHELL::Session &session) {
  const String &card = CARDS::GET::card();
  const String reached = String(GUI::GET::editing(GET::document()));
  session.print(
    String("page ") + GET::shown() + " " + told(stood(GET::document(), PAGE)));
  marks(session);
  session.print("listens " + named(GET::listening()));
  session.print("reached " + (reached.empty() ? String("none") : reached));
  session.print("subject " + (handed().empty() ? String("none") : handed()));
  session.print(GET::veiled() ? "veiled" : "not veiled");
  session.print("card " + (card.empty() ? String("none") : card));
  if (answered != nullptr && card.empty())
    session.print(String("asked ") + answered);
  session.print("frame " + GET::told(GET::frame()));
}

auto LAUNCHER::PAGES::GET::told(const Frame &frame) -> String {
  return "side " + PAGES::told(frame.side) + " page " +
         PAGES::told(frame.page) + " log " + PAGES::told(frame.log);
}
