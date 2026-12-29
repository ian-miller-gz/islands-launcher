// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::PAGES {
constexpr STRING::Hot LIBRARY = "library";
constexpr STRING::Hot STORE = "store";
constexpr STRING::Hot LOGS = "logs";
constexpr STRING::Hot SETTINGS = "settings";
constexpr STRING::Hot KEY = "page";
constexpr STRING::Hot ROOT = "root";
constexpr STRING::Hot PAGE = "page";
constexpr Float AIR = 16, BAR = 40, SIDE = 272;

struct Page {
  STRING::Hot name;
  GUI::Handle *document;
  Flag edition = false;
  void (*settle)() = nullptr;
  void (*refresh)() = nullptr;
  void (*leave)() = nullptr;
  auto (*click)(const String &id) -> Flag = nullptr;
  void (*land)(const String &id) = nullptr;
  void (*take)(const String &id) = nullptr;
  void (*commit)(const String &id) = nullptr;
  auto (*key)(const INPUT::KEYS::Event &event) -> Flag = nullptr;
};

struct Place {
  Float x = 0, y = 0, w = 0, h = 0;
};

struct Frame {
  Place side, page, log;
};

auto mount(STRING::Hot assets) -> Status;

void start();

auto open(STRING::Hot page, const String &subject = {}) -> Status;

void name(STRING::Hot page, const String &text);

void ring(STRING::Hot page, Flag on);

void listen(GUI::Handle document);

void veil(Flag on);

void place(GFX::Viewport viewport);
void react();
void refresh();
void flush(GFX::Pass &pass);

void keys();

namespace GET {
auto pages() -> const Vector<Page> &;
auto page(const String &name) -> const Page *;
auto shown() -> STRING::Hot;
auto document() -> GUI::Handle;
auto listening() -> GUI::Handle;
auto veiled() -> Flag;
auto subject() -> String;
auto frame() -> const Frame &;
auto told(const Frame &frame) -> String;
auto commands() -> const Vector<SHELL::Command> &;
}  // namespace GET
}  // namespace LAUNCHER::PAGES

namespace LAUNCHER::RAIL {
inline GUI::Handle document = GUI::NONE;

void refresh();
void flush(GFX::Pass &pass);
auto click(const String &id) -> Flag;
}  // namespace LAUNCHER::RAIL
