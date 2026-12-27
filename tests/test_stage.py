import os
import pathlib
import subprocess

import pytest

STAGE = pathlib.Path(__file__).resolve().parents[1] / 'assets' / 'stage.sh'
UNDERWAY = '.git/islands.compiling'
WAITING = '.git/islands.compiled'
BUILD = '[ -z "$BREAK" ] || kill 0\nexit ${CODE:-0}\n'
WALKER = ('-c', 'user.email=walk@islands', '-c', 'user.name=walk')


def git(folder, *arguments):
  subprocess.run(['git', *WALKER, *arguments], cwd=folder, check=True,
                 capture_output=True)


def commit(folder, name, text):
  (folder / name).write_text(text)
  git(folder, 'add', '-A')
  git(folder, 'commit', '-qm', name)


def repository(folder):
  folder.mkdir()
  git(folder, 'init', '-q', '-b', 'stable')
  commit(folder, 'cartridge.cpp', 'int one;\n')
  return folder


class Desk:
  """An engine folder with a build of two lines, and a program to compile."""

  def __init__(self, root):
    self.program = repository(root / 'program')
    self.engine = root / 'engine'
    for name, text in {'configs/make.yaml': 'version: 1\n',
                       'cartridges/build.sh': BUILD,
                       'src/one.hpp': 'one\n',
                       'build/include/two.hpp': 'two\n'}.items():
      path = self.engine / name
      path.parent.mkdir(parents=True, exist_ok=True)
      path.write_text(text)
    self.home = self.engine / 'cartridges' / '.store' / 'program'
    git(root, 'clone', '-q', '--depth', '1', '--branch', 'stable',
        f'file://{self.program}', str(self.home))

  def stage(self, *arguments, **more):
    return subprocess.run(['sh', str(STAGE), *arguments], cwd=self.engine,
                          env={**os.environ, **more}, capture_output=True,
                          start_new_session=True).returncode

  def kept(self, ref='refs/heads/stable'):
    return self.stage('kept', str(self.home), str(self.program), ref) == 0

  def broken(self):
    """A compile ended by the launcher, which then renames the mark."""
    self.stage('build', str(self.home), BREAK='1')
    os.rename(self.home / UNDERWAY, self.home / WAITING)


@pytest.fixture
def desk(tmp_path):
  return Desk(tmp_path)


def test_a_fresh_clone_is_not_kept(desk):
  assert not desk.kept()


def test_a_build_answers_its_own_code_and_leaves_no_mark(desk):
  assert desk.stage('build', str(desk.home)) == 0
  assert desk.stage('build', str(desk.home), CODE='7') == 7
  assert not (desk.home / UNDERWAY).exists()
  assert not desk.kept()


def test_a_build_broken_off_is_kept(desk):
  desk.broken()
  assert desk.kept()


def test_a_line_that_is_gone_is_kept_by_the_repository_head(desk):
  desk.broken()
  assert desk.kept('refs/heads/gone')


def test_a_mark_the_launcher_did_not_rename_is_not_kept(desk):
  desk.stage('build', str(desk.home), BREAK='1')
  assert (desk.home / UNDERWAY).exists()
  assert not desk.kept()


def test_a_build_that_goes_on_takes_the_mark_back(desk):
  desk.broken()
  desk.stage('build', str(desk.home), CODE='1')
  assert not desk.kept()


def test_a_new_release_is_not_kept(desk):
  desk.broken()
  commit(desk.program, 'cartridge.cpp', 'int two;\n')
  assert not desk.kept()


def test_an_unreached_repository_is_not_kept(desk):
  desk.broken()
  desk.program.rename(desk.program.with_name('gone'))
  assert not desk.kept()


def test_a_changed_source_is_not_kept(desk):
  desk.broken()
  (desk.home / 'cartridge.cpp').write_text('int two;\n')
  assert not desk.kept()


@pytest.mark.parametrize('name', [
  'configs/make.yaml', 'cartridges/build.sh', 'src/one.hpp',
  'build/include/two.hpp'])
def test_another_engine_is_not_kept(desk, name):
  desk.broken()
  path = desk.engine / name
  stamp = path.stat().st_mtime_ns
  path.write_text(path.read_text() + '# more\n')
  os.utime(path, ns=(stamp, stamp))
  assert not desk.kept()


def test_a_part_cloned_beside_the_sources_is_compared_too(desk, tmp_path):
  part = repository(tmp_path / 'part')
  git(tmp_path, 'clone', '-q', '--depth', '1', '--branch', 'stable',
      f'file://{part}', str(desk.home / 'plugins'))
  desk.broken()
  assert desk.kept()
  commit(part, 'cartridge.cpp', 'int two;\n')
  assert not desk.kept()
