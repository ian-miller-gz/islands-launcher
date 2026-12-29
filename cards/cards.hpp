// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::CARDS {
inline GUI::Handle document = GUI::NONE;

constexpr Float REST = 0.5f;

struct Question {
  String subject;
  String title, line;
  String act, keep;
  void (*taken)(const String &subject) = nullptr;
  auto (*stands)(const String &subject) -> Flag = nullptr;
};

auto titled(
  const String &key, const String &name, const Vector<String> &rest = {})
  -> String;

auto ask(const Question &question) -> Status;

auto show(STRING::Hot card, Flag on) -> Status;

void drop();

auto click(const String &id) -> Flag;

auto key(const INPUT::KEYS::Event &event) -> Flag;

void react();
void refresh();
void flush(GFX::Pass &pass);

namespace GET {
auto standing() -> Flag;
auto card() -> const String &;
}  // namespace GET
}  // namespace LAUNCHER::CARDS

namespace LAUNCHER::CARDS::IDS {
constexpr STRING::Hot GROUND = "ground";
constexpr STRING::Hot QUESTION = "question";
constexpr STRING::Hot TITLE = "asktitle";
constexpr STRING::Hot LINE = "askline";
constexpr STRING::Hot KEEP = "askkeep";
constexpr STRING::Hot ACT = "askact";
}  // namespace LAUNCHER::CARDS::IDS
