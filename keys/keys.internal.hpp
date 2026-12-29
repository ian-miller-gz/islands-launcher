// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::KEYS {
constexpr STRING::Hot NOTHING = "";
constexpr INPUT::KEYS::Event TAB = {
  .action = INPUT::KEYS::TEXT, .codepoint = INPUT::KEYS::TAB};

constexpr Door DOORS[] = {
  {'1', PAGES::LIBRARY, "key.library"},
  {'2', PAGES::STORE, "key.store"},
  {'3', PAGES::LOGS, "key.logs"},
  {'4', PAGES::SETTINGS, "key.settings"}};

auto held(GUI::Handle document) -> String;

void release(GUI::Handle document);

auto beside(GUI::Handle document) -> Flag;

auto fenced() -> String;
}  // namespace LAUNCHER::KEYS

namespace LAUNCHER::KEYS::RING {
struct Mark {
  Whole generation = 0;
  String reached;
};
auto mark(GUI::Handle document) -> Mark &;

auto window() -> GUI::Handle;
void seek();
void open(GUI::Handle document);

void yield(GUI::Handle page);

void rise(GUI::Handle page);
void settle(GUI::Handle page);
void forget();
}  // namespace LAUNCHER::KEYS::RING
