// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

namespace LAUNCHER::LINE {

constexpr STRING::Hot STABLE = "stable";
constexpr STRING::Hot LATEST = "latest";
constexpr STRING::Hot LINES[] = {STABLE, LATEST};
constexpr STRING::Hot PATH = "configs/release.yaml";
constexpr STRING::Hot KEY = "release";
constexpr STRING::Hot SEAT = "cartridges/.core/launcher";
constexpr STRING::Hot CLONE = ".git";
constexpr STRING::Hot RESTARTING = "store.step.restarting";
constexpr STRING::Hot SKIPPED = "skipped";
constexpr STRING::Hot RECORD = "installed.yaml";
constexpr STRING::Hot INSTALLED = "installed";
constexpr STRING::Hot UPDATE = "update";
constexpr STRING::Hot WAITING = "everything.closing";
constexpr STRING::Hot EXCHANGING = "everything.exchange";
constexpr STRING::Hot UPDATED = "islands.update";
constexpr STRING::Hot FINISHED = "everything.finished";
constexpr STRING::Hot NEXT = ".next", LOCK = ".lock";
constexpr STRING::Hot FORMER = "ISLANDS_TMPDIR";
constexpr STRING::Hot ITEM = ".islands";
constexpr Whole AHEAD = 10;
constexpr Float FOUND = 0.05f, FETCHED = 0.85f, SWAP = 0.95f;
extern const STRING::Hot RUNNER, SEATED, CHANNEL, WAIT, RESTART;
extern const STRING::Hot DEAF, STATUS;
constexpr Whole NAMED = 6;
constexpr STRING::Hot CARTRIDGES = "configs/lines.yaml";
constexpr STRING::Hot LAUNCHER = "launcher";

struct Choice {
  String leaf;
  String line;
  String tip;
};

inline String followed = STABLE;
inline String skipped;
inline STORE::Offer offer = {.repository = SEAT, .leaf = ITEM};
inline Vector<Choice> choices;
inline String wanted;
inline String held;
inline Flag stands = false;
inline Flag resumed = false;

void read();
void write();
void pick(const String &line);
void ask(const String &leaf);
void take(const String &leaf, const String &line);
void follow();
void check();
void desist();
void poll();
void close();
void recall(const String &version);
void reckon();
void renew();
void resume();
void rejoin();
void settle();
auto stop() -> Flag;
void load();
void set(const String &leaf, const String &line);
void mark(const String &leaf, const String &tip);
}  // namespace LAUNCHER::LINE
