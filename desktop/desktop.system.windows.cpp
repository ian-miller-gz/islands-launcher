// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"
#include "desktop.internal.hpp"

#if SR_PLATFORM == SR_WINDOWS
#define NOMINMAX
#define NOUSER
#include <windows.h>

namespace LAUNCHER::DESKTOP::SYSTEM {
namespace {
constexpr STRING::Hot RUNNER = "call ", SCRIPT = "desktop.cmd";
constexpr STRING::Hot PLACES[] = {
  "Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
  "Control Panel\\Desktop", "Control Panel\\Accessibility\\HighContrast"};

struct Watch {
  HKEY key = nullptr;
  HANDLE event = nullptr;
};

Vector<Watch> watches;

void listen(const Watch &watch) {
  RegNotifyChangeKeyValue(
    watch.key, FALSE, REG_NOTIFY_CHANGE_LAST_SET, watch.event, TRUE);
}

void open() {
  for (const STRING::Hot place : PLACES) {
    Watch watch;
    if (RegOpenKeyExA(HKEY_CURRENT_USER, place, 0, KEY_NOTIFY, &watch.key) != 0)
      continue;
    watch.event = CreateEventA(nullptr, FALSE, FALSE, nullptr);
    listen(watch);
    watches.push_back(watch);
  }
}
}  // namespace
}  // namespace LAUNCHER::DESKTOP::SYSTEM

auto LAUNCHER::DESKTOP::SYSTEM::first(const String &assets) -> String {
  if (watches.empty()) open();
  return next(assets);
}

auto LAUNCHER::DESKTOP::SYSTEM::next(const String &assets) -> String {
  return RUNNER + SHELL::OS::quote(assets + SCRIPT);
}

auto LAUNCHER::DESKTOP::SYSTEM::changed(const Vector<String> &) -> Flag {
  Flag any = false;
  for (const Watch &watch : watches) {
    if (WaitForSingleObject(watch.event, 0) != WAIT_OBJECT_0) continue;
    listen(watch);
    any = true;
  }
  return any;
}

void LAUNCHER::DESKTOP::SYSTEM::close() {
  for (const Watch &watch : watches) {
    RegCloseKey(watch.key);
    CloseHandle(watch.event);
  }
  watches.clear();
}
#endif
