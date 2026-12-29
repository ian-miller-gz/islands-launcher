// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <atomic>
#include <memory>

namespace LAUNCHER::WIRE {
struct Transfer {
  String url;
  void (*taken)(Transfer &transfer) = nullptr;
  String into;
  NETWORK::WEB::Result answer = {};
  NETWORK::WEB::Watch watch;
  std::atomic<Flag> done = false;
};

void send(const std::shared_ptr<Transfer> &transfer, Flag first);

void poll();

void close();

namespace GET {
auto idle() -> Flag;
auto served(const NETWORK::WEB::Result &answer) -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::WIRE
