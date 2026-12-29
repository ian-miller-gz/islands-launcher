// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <deque>

namespace LAUNCHER::STORE {

inline GUI::Handle document = GUI::NONE;

struct State {
  String key;
  Vector<String> parts;
};

struct Offer {
  String repository;
  String description;
  String name;
  String title;
  String label;
  String release;
  String held;
  String entry;
  String leaf;
  State state;
  String tip;
  String engine;
  String line;
  String
    fault;
  Flag reaching = false;
  Flag installed = false;
  Flag linked = false;
  Flag packed = false;
};

constexpr STRING::Hot LIST = "cartridges/.core/launcher/assets/store.yaml";
constexpr STRING::Hot STAGING = "cartridges/.store";
constexpr STRING::Hot BEFORE = "previous";
constexpr STRING::Hot LINKS = "configs/links.yaml";
constexpr STRING::Hot LINKED = "links";
constexpr STRING::Hot LINK = "link";
constexpr STRING::Hot SUFFIX = ".git";
constexpr STRING::Hot PROBE = "git ls-remote --exit-code ";
constexpr STRING::Hot REPOSITORY = "repository";
constexpr STRING::Hot DESCRIBED = "description";
constexpr STRING::Hot TITLED = "name";
constexpr STRING::Hot FORGE = "https://github.com/";
constexpr STRING::Hot RAW = "https://raw.githubusercontent.com/";
constexpr STRING::Hot REVISION = "HEAD";
constexpr STRING::Hot SCHEME = "://";
constexpr STRING::Hot PREFIX = "islands-";
constexpr STRING::Hot WANT = "install";
constexpr STRING::Hot RELEASES = "/releases/download/";
constexpr Whole SERVED = 200;
constexpr Whole ABSENT = 404;

struct Step {
  STRING::Hot key;
  auto (*call)(const Offer &offer) -> String;
  auto (*held)(Offer &offer) -> Flag;
  auto (*wait)(Offer &offer) -> Whole = nullptr;
  STRING::Hot fault = FAILED;
};

inline std::deque<Offer> offers;
inline Whole installing = ISLANDS::SELECT::NONE;
inline String wanted;

void load();
auto verify(Offer &offer, const String &folder) -> Flag;
void run(Offer &offer, const Vector<Step> &walk);
void begin(Whole row, const Vector<Step> &walk);
void poll();
void leave();
void note(const String &line);
void fail(Offer &offer, STRING::Hot key, const Vector<String> &lines);
auto quiet(const Offer &offer) -> String;
auto ended(Offer &offer) -> Flag;
void seek();
void reach();
auto keep(const String &repository) -> STRING::Hot;
void argued();
void remove(Whole row);
void refresh();
void visit();
void settle();
auto click(const String &id) -> Flag;
void press(const String &leaf, Act act);
void watch(const String &leaf, Act act);
void claim();
}  // namespace LAUNCHER::STORE
