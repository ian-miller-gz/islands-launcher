#!/bin/sh
underway=.git/islands.compiling
waiting=.git/islands.compiled

tools() {
  {
    cat configs/make.yaml cartridges/build.sh
    find src/ build/include/ -name '*.hpp' -type f | sort | xargs cat
    g++ --version
  } 2>/dev/null | git hash-object --stdin
}

tip() { git ls-remote "$1" "$2" 2>/dev/null | cut -f1; }

unchanged() {
  [ -n "$2" ] && [ "$(git -C "$1" rev-parse HEAD)" = "$2" ] &&
    [ -z "$(git -C "$1" status --porcelain --untracked-files=no)" ]
}

parts() {
  for part in "$1"/*/.git; do
    [ -e "$part" ] || continue
    part=${part%/.git}
    branch=$(git -C "$part" symbolic-ref HEAD) || return 1
    origin=$(git -C "$part" config remote.origin.url) || return 1
    unchanged "$part" "$(tip "$origin" "$branch")" || return 1
  done
}

kept() {
  [ -s "$1/$waiting" ] && [ "$(cat "$1/$waiting")" = "$(tools)" ] || return 1
  wanted=$(tip "$2" "$3")
  [ -n "$wanted" ] || wanted=$(tip "$2" HEAD)
  unchanged "$1" "$wanted" && parts "$1"
}

build() {
  rm -f "$1/$waiting"
  tools >"$1/$underway"
  bash cartridges/build.sh --optimized "$1"
  code=$?
  rm -f "$1/$underway"
  return $code
}

export GIT_TERMINAL_PROMPT=0
"$@"
