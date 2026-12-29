// SPDX-License-Identifier: AGPL-3.0-or-later
#include <filesystem>

#include <cartridge.hpp>

#include "../cartridge.hpp"
#include "known.internal.hpp"

namespace fs = std::filesystem;
using LAUNCHER::STORE::Offer;

namespace LAUNCHER::KNOWN {
namespace {
using LAUNCHER::WIRE::Transfer;

void write(Transfer &transfer) {
  if (!WIRE::GET::served(transfer.answer)) return;
  std::error_code slip;
  fs::create_directories(transfer.into, slip);
  const String file = (fs::path(transfer.into) / MANIFEST).string();
  IO::STREAMS::Output out(file, std::ios::binary);
  out << transfer.answer.body;
  if (out.flush()) return;
  transfer.answer.status = 0;
  transfer.answer.error = "cannot write " + file;
}

void look(const Offer &offer, Transfer &transfer) {
  transfer.answer = {.ok = true, .status = STORE::ABSENT};
  IO::STREAMS::Input in(transfer.url);
  if (in && !STORE::GET::named(offer)) {
    transfer.answer.body.assign(std::istreambuf_iterator<Char>(in), {});
    transfer.answer.status = STORE::SERVED;
  }
  write(transfer);
  transfer.done = true;
}

auto sent(const Offer &offer, const String &revision, Flag first)
  -> std::shared_ptr<Transfer> {
  auto transfer = std::make_shared<Transfer>();
  transfer->url = STORE::GET::manifest(offer, revision);
  transfer->taken = write;
  transfer->into = STORE::GET::scratch(offer);
  const Flag near = transfer->url.find(STORE::SCHEME) == String::npos;
  if (near || STORE::GET::named(offer))
    look(offer, *transfer);
  else
    WIRE::send(transfer, first);
  return transfer;
}

auto sorted(const Transfer &transfer) -> Answer {
  if (!transfer.answer.ok) return Answer::NONE;
  if (!WIRE::GET::served(transfer.answer)) return Answer::ABSENT;
  const Flag bare = CARTRIDGE::MANIFEST::read(transfer.into).name.empty();
  return bare ? Answer::FOREIGN : Answer::SERVED;
}
}  // namespace
}  // namespace LAUNCHER::KNOWN

auto LAUNCHER::KNOWN::begin(const Offer &offer, Flag first) -> Ask {
  return {
    .leaf = offer.leaf,
    .transfer = sent(offer, STORE::GET::branch(offer), first)};
}

auto LAUNCHER::KNOWN::heard(
  Ask &ask, const Offer &offer, Flag first, Answer &answer) -> Flag {
  if (!ask.transfer->done.load(std::memory_order_acquire)) return false;
  answer = sorted(*ask.transfer);
  if (answer != Answer::ABSENT || ask.last) return true;
  ask.last = true;
  ask.transfer = sent(offer, STORE::REVISION, first);
  return false;
}
