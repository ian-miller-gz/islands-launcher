// SPDX-License-Identifier: AGPL-3.0-or-later
#include <threads.hpp>
#include <utility>

#include "../cartridge.hpp"

namespace LAUNCHER::WIRE {
namespace {
struct Desk {
  std::shared_ptr<Transfer> current;
  THREADS::Shared<Flag> busy = false;
  THREADS::Signal asked{THREADS::EMPTY};
  THREADS::Worker worker;
};

Desk desk;
Vector<std::shared_ptr<Transfer>> line;

void carry(Transfer &transfer) {
  transfer.answer = NETWORK::WEB::get(transfer.url, transfer.watch);
  if (transfer.taken != nullptr) transfer.taken(transfer);
  transfer.done.store(true, std::memory_order_release);
}

void run(THREADS::Token token) {
  while (true) {
    desk.asked.acquire();
    if (token.stop_requested()) return;
    carry(*desk.current);
    desk.busy.store(false, std::memory_order_release);
    desk.busy.notify_one();
  }
}

auto underway() -> Flag { return desk.busy.load(std::memory_order_acquire); }
}  // namespace
}  // namespace LAUNCHER::WIRE

void LAUNCHER::WIRE::send(
  const std::shared_ptr<Transfer> &transfer, Flag first) {
  line.insert(first ? line.begin() : line.end(), transfer);
  poll();
}

void LAUNCHER::WIRE::poll() {
  if (underway()) return;
  desk.current.reset();
  std::erase_if(line, [](const std::shared_ptr<Transfer> &transfer) {
    return transfer->watch.stopped.load();
  });
  if (line.empty()) return;
  desk.current = std::exchange(line.front(), nullptr);
  line.erase(line.begin());
  desk.busy.store(true, std::memory_order_relaxed);
  if (!desk.worker.joinable()) desk.worker = THREADS::Worker(run);
  desk.asked.release();
}

void LAUNCHER::WIRE::close() {
  line.clear();
  if (!desk.worker.joinable()) return;
  if (desk.current) desk.current->watch.stopped = true;
  desk.busy.wait(true, std::memory_order_acquire);
  desk.worker.request_stop();
  desk.asked.release();
  desk.worker.join();
  desk.worker = {};
  desk.current.reset();
}

auto LAUNCHER::WIRE::GET::idle() -> Flag { return !underway() && line.empty(); }

auto LAUNCHER::WIRE::GET::served(const NETWORK::WEB::Result &answer) -> Flag {
  return answer.ok && answer.status == STORE::SERVED;
}
