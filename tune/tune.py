# SPDX-License-Identifier: AGPL-3.0-or-later
import http.server
import json
import os
import re
import subprocess
import sys
import tempfile

HOME = os.path.dirname(os.path.abspath(__file__))
SHADERS = os.path.join(HOME, '..', 'assets', 'shaders')
PAGE = os.path.join(HOME, 'page.html')
LOOKS = os.path.join(HOME, 'looks.json')
PORT = 8377
FIXED = ('ROW', 'TAU')
SCALAR = re.compile(
  r'^static const float (\w+) = ([-0-9.e]+);$', re.M)
TRIPLE = re.compile(
  r'^static const float3 (\w+) = float3\(([^)]*)\);$', re.M)
BUFFER = re.compile(r'cbuffer Idle[^{]*\{[^}]*\};')

COUNT = 'count'
THEMES = {
  'idle': {
    'title': 'Light',
    'file': 'idle.fragment',
    'groups': [
      ('Sphere', [
        ('BACK', 'Viewpoint distance from centre', 0, 0.95),
        ('FOCAL', 'Zoom', 0.3, 2.5),
        ('TILT', 'Roll of the turning axis', -1.5, 1.5),
        ('LEAN', 'Pitch of the turning axis', -0.6, 0.6),
        ('SPIN', 'Turning speed', -0.2, 0.2)]),
      ('Lattice', [
        ('CELLS', 'Hexagons per radian', 2, 40),
        ('STROKE', 'Line width', 0.002, 0.12),
        ('LINE', 'Line strength away from the light', 0, 1),
        ('LIFT', 'Extra line strength in the light', 0, 1),
        ('INK', 'Line color depth in the light', 0, 2.5),
        ('MESH', 'Fine mesh cells per hexagon', 1, 8),
        ('WEB', 'Fine mesh strength in the light', 0, 1)]),
      ('Light pools', [
        ('LAMPS', 'Number of pools', 0, 6, COUNT),
        ('CAP', 'Pool size (smaller value, larger pool)', 0, 0.98),
        ('DEPTH', 'Tint strength on the ground', 0, 1.5),
        ('ORBIT', 'Travel speed', -0.3, 0.3),
        ('WANDER', 'Up and down wander', 0, 1.5)]),
      ('Ribbons', [
        ('BANDS', 'Strength', 0, 1.5),
        ('STRANDS', 'Number of ribbons', 0, 9, COUNT),
        ('GAP', 'Distance between ribbons', 0, 0.8),
        ('WAVE', 'Wave height', 0, 0.5),
        ('BLUR', 'Thickness', 0.00005, 0.05),
        ('FLOW', 'Wave speed', 0, 0.5)]),
      ('Sparks', [
        ('SPARKS', 'Strength', 0, 2),
        ('SOW', 'Density', 2, 60),
        ('FLECK', 'Size', 0.0005, 0.03),
        ('WINK', 'Twinkle speed', 0, 6)]),
      ('Square tiles', [
        ('TILES', 'Tiles down the window', 2, 40),
        ('GROUT', 'Gap between tiles', 0, 0.5),
        ('KERF', 'Outline width', 0.005, 0.3),
        ('REST', 'Outline strength at rest', 0, 1),
        ('BUSY', 'Share of tiles active at once', 0, 1),
        ('TEMPO', 'How often tiles change', 0, 2),
        ('SOAK', 'Saturation of what lies beneath', 0, 3),
        ('SHEEN', 'Metallic shimmer', 0, 2),
        ('FROST', 'Frosted glass', 0, 1),
        ('SMEAR', 'Frost blur width', 0.001, 0.08),
        ('DRAIN', 'Frost loss of color', 0, 1),
        ('BURN', 'Burning outline', 0, 3),
        ('SWEEP', 'Burn falling down one column', 0, 4),
        ('FALL', 'Column falls per second', 0, 1),
        ('TAIL', 'Length of the falling burn', 0.02, 1),
        ('CLEAR', 'Share of tiles fully transparent', 0, 1),
        ('CLUMP', 'Size of transparent clusters', 0.5, 12),
        ('SCATTER', 'Looseness and single tiles', 0, 1),
        ('MERGE', 'Share of tiles joined into large panes', 0, 1),
        ('LENS', 'Thick glass: magnifies what lies beneath', -1, 1),
        ('BEVEL', 'Bevelled edge', 0, 2),
        ('GLEAM', 'Band of light gliding across the tiles', 0, 1.5),
        ('GLIDE', 'Speed of the gliding light', 0, 2)]),
      ('Colors', [
        ('PAPER', 'Ground'), ('MIST', 'Lines away from the light'),
        ('PINK', 'Pink'), ('MINT', 'Green'), ('SKY', 'Blue'),
        ('STEEL', 'Metal of the tiles'), ('RIM', 'Tile outline'),
        ('GOLD', 'Burning outline')])]},
  'shade': {
    'title': 'Dark',
    'file': 'shade.fragment',
    'groups': [
      ('Ribbons', [
        ('RIBBONS', 'Number of ribbons', 0, 12, COUNT),
        ('PACE', 'Speed', 0, 0.5),
        ('SPREAD', 'Distance between ribbons', 0, 0.5),
        ('STAGGER', 'Unevenness of spacing', 0, 0.3),
        ('SWING', 'Wave height', 0, 0.4),
        ('HAZE', 'Glow width', 0.0005, 0.2),
        ('GLOW', 'Glow strength', 0, 0.6),
        ('THREAD', 'Core width', 0.000002, 0.001),
        ('GLINT', 'Core strength', 0, 1.5),
        ('BREATH', 'Brightness variation along a ribbon', 0, 0.5)]),
      ('Sparks', [
        ('SPARKS', 'Strength', 0, 3),
        ('SOW', 'Density', 2, 80),
        ('FLECK', 'Size', 0.0005, 0.03),
        ('WINK', 'Twinkle speed', 0, 6),
        ('WAFT', 'Drift speed', 0, 0.1)]),
      ('Triangular prisms', [
        ('FACETS', 'Triangles down the window', 1, 30),
        ('SEAM', 'Gap between triangles', 0, 0.2),
        ('CANT', 'Resting tilt', 0, 1.5),
        ('TUMBLE', 'Rocking angle', 0, 1.5),
        ('FLIPS', 'Share of triangles turning right over', 0, 1),
        ('ROLL', 'Turning speed', 0, 1),
        ('BEND', 'Refraction strength', 0, 0.5),
        ('PRISM', 'Color splitting', 0, 1.5),
        ('GLASS', 'Glint on a face', 0, 3),
        ('EDGE', 'Edge highlight', 0, 3)]),
      ('Ground', [
        ('DIM', 'Darkening toward the corners', 0, 2)]),
      ('Colors', [
        ('DEEP', 'Ground, top'), ('FLOOR', 'Ground, bottom'),
        ('ROSE', 'Rose'), ('MINT', 'Green'), ('BLUE', 'Blue')])]}}


def path(theme, suffix):
  return os.path.join(SHADERS, THEMES[theme]['file'] + suffix)


def written(theme):
  return os.path.join(SHADERS, 'src', THEMES[theme]['file'] + '.hlsl')


def source(theme):
  with open(written(theme)) as stream:
    return stream.read()


def defaults(text):
  found = {}
  for name, value in SCALAR.findall(text):
    if name not in FIXED:
      found[name] = float(value)
  for name, parts in TRIPLE.findall(text):
    found[name] = [float(part) for part in parts.split(',')]
  return found


def run(*command):
  done = subprocess.run(command, capture_output=True, text=True)
  if done.returncode != 0:
    raise RuntimeError((done.stderr or done.stdout).strip())
  return done.stdout


def live(text, names):
  slots = {name: index for index, name in enumerate(names)}

  def scalar(match):
    if match.group(1) not in slots: return match.group(0)
    return f'#define {match.group(1)} (knob[{slots[match.group(1)]}].x)'

  def triple(match):
    return f'#define {match.group(1)} (knob[{slots[match.group(1)]}].rgb)'

  text = BUFFER.sub(
    'cbuffer Idle : register(b0, space3) {\n  float time;\n'
    '  float aspect;\n  float pad0;\n  float pad1;\n'
    f'  float4 knob[{len(names)}];\n}};', text)
  return TRIPLE.sub(triple, SCALAR.sub(scalar, text))


def translated(theme, names):
  with tempfile.TemporaryDirectory() as scratch:
    hlsl = os.path.join(scratch, 'live.fragment.hlsl')
    spirv = os.path.join(scratch, 'live.fragment.spv')
    with open(hlsl, 'w') as stream:
      stream.write(live(source(theme), names))
    run('shadercross', hlsl, '-s', 'HLSL', '-d', 'SPIRV', '-t', 'fragment',
        '-o', spirv)
    return run('spirv-cross', spirv, '--es', '--version', '300')


def described(theme):
  values = defaults(source(theme))
  groups, names = [], []
  for title, rows in THEMES[theme]['groups']:
    knobs = []
    for name, label, *span in rows:
      names.append(name)
      knobs.append({
        'name': name, 'label': label, 'value': values[name],
        'low': span[0] if span else None,
        'high': span[1] if span else None,
        'whole': len(span) > 2})
    groups.append({'title': title, 'knobs': knobs})
  missed = sorted(set(values) - set(names))
  if missed:
    raise RuntimeError(f'{theme}: no control lists {", ".join(missed)}')
  return {
    'title': THEMES[theme]['title'], 'groups': groups, 'names': names,
    'glsl': translated(theme, names)}


def looks():
  if not os.path.exists(LOOKS): return {}
  with open(LOOKS) as stream:
    return json.load(stream)


def keep(theme, name, values):
  if theme not in THEMES:
    raise RuntimeError(f'no background named {theme}')
  held = looks()
  if values is None:
    held.get(theme, {}).pop(name, None)
  else:
    held.setdefault(theme, {})[name] = values
  with open(LOOKS, 'w') as stream:
    json.dump(held, stream, indent=1, sort_keys=True)
    stream.write('\n')


def page():
  with open(PAGE) as stream:
    text = stream.read()
  data = {theme: described(theme) for theme in THEMES}
  held = looks()
  for theme in data:
    data[theme]['looks'] = held.get(theme, {})
  return text.replace('"__DATA__"', json.dumps(data))


def number(value):
  text = f'{float(value):.5g}'
  if 'e' in text:
    text = f'{float(value):.8f}'.rstrip('0')
  return text if '.' in text else text + '.0'


def apply(theme, values):
  text = source(theme)
  known = defaults(text)
  for name, value in values.items():
    if name not in known:
      raise RuntimeError(f'{theme} has no value named {name}')
    if isinstance(known[name], list):
      parts = ', '.join(number(part) for part in value)
      text = re.sub(
        rf'^static const float3 {name} = float3\([^)]*\);$',
        f'static const float3 {name} = float3({parts});', text, flags=re.M)
    else:
      text = re.sub(
        rf'^static const float {name} = [-0-9.e]+;$',
        f'static const float {name} = {number(value)};', text, flags=re.M)
  with open(written(theme), 'w') as stream:
    stream.write(text)
  bake(theme)


def bake(theme):
  spirv = path(theme, '.spv')
  run('shadercross', written(theme), '-s', 'HLSL', '-d', 'SPIRV', '-t',
      'fragment', '-o', spirv)
  run('tint', spirv, '-o', path(theme, '.wgsl'))


class Handler(http.server.BaseHTTPRequestHandler):
  def answer(self, status, kind, body):
    self.send_response(status)
    self.send_header('Content-Type', kind)
    self.send_header('Content-Length', str(len(body)))
    self.send_header('Cache-Control', 'no-store')
    self.end_headers()
    self.wfile.write(body)

  def do_GET(self):
    if self.path != '/':
      return self.answer(404, 'text/plain', b'not found')
    try:
      self.answer(200, 'text/html; charset=utf-8', page().encode())
    except (RuntimeError, OSError, KeyError) as error:
      self.answer(500, 'text/plain; charset=utf-8', str(error).encode())

  def do_POST(self):
    if self.path not in ('/apply', '/looks'):
      return self.answer(404, 'text/plain', b'not found')
    try:
      size = int(self.headers.get('Content-Length', '0'))
      order = json.loads(self.rfile.read(size))
      if self.path == '/looks':
        keep(order['theme'], order['name'], order['values'])
      else:
        apply(order['theme'], order['values'])
      self.answer(200, 'text/plain', b'written')
    except (RuntimeError, OSError, KeyError, ValueError) as error:
      self.answer(500, 'text/plain; charset=utf-8', str(error).encode())

  def log_message(self, *arguments):
    pass


def main():
  word = sys.argv[1] if len(sys.argv) > 1 else 'serve'
  if word == 'bake':
    for theme in THEMES:
      bake(theme)
    return 0
  if word == 'page':
    sys.stdout.write(page())
    return 0
  if word != 'serve':
    print('usage: tune.py [serve [port]|bake|page]', file=sys.stderr)
    return 2
  port = int(sys.argv[2]) if len(sys.argv) > 2 else PORT
  server = http.server.HTTPServer(('127.0.0.1', port), Handler)
  print(f'Background tuner: http://127.0.0.1:{port}/  (Ctrl+C stops it)')
  try:
    server.serve_forever()
  except KeyboardInterrupt:
    pass
  return 0


if __name__ == '__main__':
  sys.exit(main())
