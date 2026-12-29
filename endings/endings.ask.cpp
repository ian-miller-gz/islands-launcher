// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

namespace LAUNCHER::ENDINGS {
namespace {
constexpr STRING::Hot COST = "stop.cost", OWN = "stop.cost.";

auto running(const Run &run) -> Flag {
  return run.stage == Stage::RUNNING && !RUNS::GET::closing(run);
}

auto hangs(const Run &run) -> Flag {
  return RUNS::GET::stuck(run) || RUNS::GET::stalled(run);
}

template <auto (*HOLDS)(const Run &run)->Flag>
auto stands(const String &subject) -> Flag {
  const Run *run = RUNS::GET::run(STRING::number<Whole>(subject));
  return run != nullptr && HOLDS(*run);
}

template <auto (*ACT)(Whole process)->Flag>
void take(const String &subject) {
  ACT(STRING::number<Whole>(subject));
}

auto cost(const Run &run) -> String {
  const String own = OWN + LAUNCHER::GET::leaf(run.directory);
  return TEXT::get(TEXT::GET::held(own) ? own : String(COST));
}
}  // namespace
}  // namespace LAUNCHER::ENDINGS

void LAUNCHER::ENDINGS::stop(Whole process) {
  const String subject = std::to_string(process);
  if (!stands<running>(subject)) return;
  const Run &run = *RUNS::GET::run(process);
  const String name = LOGS::GET::called(run);
  CARDS::ask(
    {.subject = subject,
     .title = CARDS::titled("stop.ask", name),
     .line = cost(run),
     .act = TEXT::fill("stop.act", name),
     .keep = TEXT::get("stop.keep"),
     .taken = take<LAUNCHER::stop>,
     .stands = stands<running>});
}

void LAUNCHER::ENDINGS::end(Whole process) {
  const String subject = std::to_string(process);
  if (!stands<hangs>(subject)) return;
  const String name = LOGS::GET::called(*RUNS::GET::run(process));
  CARDS::ask(
    {.subject = subject,
     .title = CARDS::titled("end.ask", name),
     .line = TEXT::get("end.cost"),
     .act = TEXT::fill("end.act", name),
     .keep = TEXT::get("end.keep"),
     .taken = take<RUNS::end>,
     .stands = stands<hangs>});
}
