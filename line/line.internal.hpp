// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <filesystem>
#include <memory>
#include <span>

namespace LAUNCHER::LINE::INSTALLER {
struct Report {
  Whole group = 0;
  String ready;
  String last;
  Whole code = 0;
  Flag ended = false;
};

struct Job {
  Flag begun = false;
  Flag joined = false;
  Flag settled = false;
  Flag leaving = false;
  Flag loaded = false;
  Report report;
  STORE::ASSET::Amount amount;
  std::shared_ptr<WIRE::Transfer> size;
  Float share = 0, looked = 0;
};
inline Job job;

extern const STRING::Hot DETACHED, ASSIGN, VALUE, ASSIGNED, REPORTED;
extern const std::span<const STRING::Hot> TEMPORARY;

auto file() -> std::filesystem::path;
auto folder() -> std::filesystem::path;
auto beside(STRING::Hot suffix) -> std::filesystem::path;

auto rest(STORE::Offer &offer) -> Whole;
auto fetch(STORE::Offer &offer) -> Whole;
auto prepare(STORE::Offer &offer) -> Whole;
auto leave(STORE::Offer &offer) -> Whole;

void start();
auto report() -> Report;
auto holder() -> Whole;
auto works() -> Flag;
auto stop() -> Flag;
void clear(const Vector<std::filesystem::path> &left);
auto clearing() -> Flag;
void sweep();
void quit();

void restore();

void look();
void weigh();
void count();
}  // namespace LAUNCHER::LINE::INSTALLER
