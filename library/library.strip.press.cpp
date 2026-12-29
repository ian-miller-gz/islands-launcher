// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

void LAUNCHER::LIBRARY::STRIP::log(Whole row) {
  const Run *run = RUNS::GET::run(drawn[row].process);
  if (run != nullptr) open(*run);
}

void LAUNCHER::LIBRARY::STRIP::open(const Run &run) {
  const String log = RUNS::GET::log(run);
  PAGES::open(PAGES::LOGS, log.empty() ? std::to_string(run.process) : log);
}

void LAUNCHER::LIBRARY::STRIP::act(Whole row) {
  if (drawn[row].act != nullptr) drawn[row].act(drawn[row].process);
}

void LAUNCHER::LIBRARY::STRIP::clear(Whole row) {
  RUNS::clear(drawn[row].process);
}
