// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

namespace LAUNCHER::SOURCES {

struct Source {
  String leaf;
  String repository;
  String branch;
  Flag local = false;
};

constexpr STRING::Hot PATH = "configs/sources.yaml";
constexpr STRING::Hot KEY = "sources";

constexpr STRING::Hot EMPTY = STORE::EMPTY;
constexpr STRING::Hot TAKEN = "source.taken";
constexpr STRING::Hot FULL = "source.several";
constexpr STRING::Hot KEPT = "source.kept";
constexpr STRING::Hot FINDING = "source.finding";
constexpr STRING::Hot FOUND = "source.found";
constexpr STRING::Hot NONE = "source.none";
constexpr STRING::Hot UNREACHED = "source.unanswered";
constexpr STRING::Hot LOCAL = "source.folder";
constexpr STRING::Hot REMOTE = "source.web";
constexpr STRING::Hot ELSEWHERE = "source.elsewhere";

namespace KEYS {
constexpr STRING::Hot LEAF = "leaf";
constexpr STRING::Hot REPOSITORY = "repository";
constexpr STRING::Hot BRANCH = "branch";
constexpr STRING::Hot LOCAL = "local";
}  // namespace KEYS

inline Vector<Source> sources;
inline String noted;
inline Source sought;
inline Vector<String> found;
inline String marked;

void read();
void write();
auto keep(Source &source) -> STRING::Hot;
void drop(const String &leaf, const String &branch);
void find(const Source &source);
void poll();

namespace CARD {
inline Flag local = false;
inline String leaf;

void ask(const String &program, STRING::Hot door);
void leave();
void drop();
auto draft() -> Source;
void find();
void add();
void remove();
void flip();
void refresh();
void list();
auto click(const String &id) -> Flag;
void land(const String &id);
auto key(const INPUT::KEYS::Event &event) -> Flag;

namespace GET {
auto standing() -> Flag;
auto program() -> const String &;
auto branches() -> Vector<String>;
}  // namespace GET
}  // namespace CARD

namespace GET {
auto refusal(const Source &source) -> STRING::Hot;
auto named(const String &leaf) -> Vector<const Source *>;
auto source(const String &leaf, const String &branch) -> const Source *;
auto taken(const String &leaf, const String &name) -> Flag;
auto listed(const String &leaf) -> String;
auto finding() -> Flag;
auto findable() -> Flag;
}  // namespace GET
}  // namespace LAUNCHER::SOURCES
