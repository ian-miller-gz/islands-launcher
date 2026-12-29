// SPDX-License-Identifier: AGPL-3.0-or-later
#include <threads.hpp>
#include <utility>

#include "../cartridge.hpp"
#include "line.internal.hpp"

namespace fs = std::filesystem;

namespace LAUNCHER::LINE::INSTALLER {
namespace {
struct Desk {
  Vector<fs::path> left;
  THREADS::Shared<Flag> busy = false;
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Worker worker;
};

Desk desk;
Vector<fs::path> waiting;

void run(THREADS::Token token) {
  while (true) {
    desk.asked.acquire();
    if (token.stop_requested()) return;
    std::error_code slip;
    for (const fs::path &each : desk.left) fs::remove_all(each, slip);
    desk.busy.store(false, std::memory_order_release);
    desk.busy.notify_one();
  }
}

auto busy() -> Flag { return desk.busy.load(std::memory_order_acquire); }
}  // namespace
}  // namespace LAUNCHER::LINE::INSTALLER

void LAUNCHER::LINE::INSTALLER::clear(const Vector<fs::path> &left) {
  waiting.insert(waiting.end(), left.begin(), left.end());
  sweep();
}

auto LAUNCHER::LINE::INSTALLER::clearing() -> Flag {
  return busy() || !waiting.empty();
}

void LAUNCHER::LINE::INSTALLER::sweep() {
  if (waiting.empty() || busy()) return;
  desk.left = std::exchange(waiting, {});
  desk.busy.store(true, std::memory_order_relaxed);
  if (!desk.worker.joinable()) desk.worker = THREADS::Worker(run);
  desk.asked.release();
}

void LAUNCHER::LINE::close() {
  using namespace INSTALLER;
  desist();
  if (!desk.worker.joinable()) return;
  while (clearing()) {
    desk.busy.wait(true, std::memory_order_acquire);
    sweep();
  }
  desk.worker.request_stop();
  desk.asked.release();
  desk.worker.join();
  desk.worker = {};
}
