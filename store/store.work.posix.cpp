// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../cartridge.hpp"

#if SR_PLATFORM != SR_WINDOWS
#include <fcntl.h>
#include <unistd.h>

#include <csignal>

namespace LAUNCHER::STORE::WORK {
namespace {
struct Pipe {
  int out = -1;
  int in = -1;
};

auto piped(Pipe &pipe) -> Flag {
  int ends[2];
  if (pipe2(ends, O_CLOEXEC) < 0) return false;
  pipe = {.out = ends[0], .in = ends[1]};
  return true;
}

void shut(const Pipe &pipe) {
  if (pipe.out >= 0) ::close(pipe.out);
  if (pipe.in >= 0) ::close(pipe.in);
}

[[noreturn]] void become(const Pipe &feed, const Pipe &reap) {
  setsid();
  dup2(feed.out, STDIN_FILENO);
  dup2(reap.in, STDOUT_FILENO);
  dup2(reap.in, STDERR_FILENO);
  execl("/bin/sh", "sh", static_cast<char *>(nullptr));
  _exit(127);
}

auto watch() -> String {
  return "(while kill -0 " + std::to_string(getpid()) +
         "; do sleep 1; done; kill 0) </dev/null >/dev/null 2>&1 &";
}
}  // namespace
}  // namespace LAUNCHER::STORE::WORK

void LAUNCHER::STORE::WORK::open(SHELL::OS::Process &shell) {
  if (SHELL::OS::PROCESS::running(shell)) return;
  Pipe feed, reap;
  if (!piped(feed) || !piped(reap)) return shut(feed);
  const pid_t child = fork();
  if (child == 0) become(feed, reap);
  if (child < 0) return shut(feed), shut(reap);
  ::close(feed.out), ::close(reap.in);
  fcntl(reap.out, F_SETFL, O_NONBLOCK);
  std::signal(SIGPIPE, SIG_IGN);
  shell.child = child;
  shell.in = feed.in;
  shell.out = reap.out;
  SHELL::OS::PROCESS::feed(shell, watch());
}
#endif
