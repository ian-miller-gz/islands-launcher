cbuffer Idle : register(b0, space3) {
  float time;
  float aspect;
  float pad0;
  float pad1;
};

static const float TAU = 6.2831853;
static const float ROW = 1.7320508;

static const float RIBBONS = 12.0;
static const float PACE = 0.006;
static const float SPREAD = 0.0;
static const float STAGGER = 0.0474;
static const float SWING = 0.4;
static const float HAZE = 0.006457;
static const float THREAD = 0.00001517;
static const float GLOW = 0.0408;
static const float GLINT = 0.573;
static const float BREATH = 0.264;
static const float SPARKS = 0.051;
static const float SOW = 80.0;
static const float FLECK = 0.03;
static const float WINK = 1.218;
static const float WAFT = 0.0006;
static const float FACETS = 30.0;
static const float SEAM = 0.0;
static const float CANT = 0.3375;
static const float TUMBLE = 0.3285;
static const float FLIPS = 0.1;
static const float ROLL = 0.05;
static const float BEND = 0.059;
static const float PRISM = 0.666;
static const float GLASS = 0.405;
static const float EDGE = 0.219;
static const float DIM = 0.282;

static const float3 DEEP = float3(0.188, 0.082, 0.0);
static const float3 FLOOR = float3(0.118, 0.0, 0.235);
static const float3 BLUE = float3(0.102, 0.373, 0.706);
static const float3 MINT = float3(0.38, 0.82, 0.66);
static const float3 ROSE = float3(0.929, 0.2, 0.231);

float turn() { return time * PACE; }

float toss(float2 seed) {
  return frac(sin(dot(seed, float2(127.1, 311.7))) * 43758.5453);
}

float2 pair(float2 seed) {
  const float2 mixed = float2(
    dot(seed, float2(127.1, 311.7)), dot(seed, float2(269.5, 183.3)));
  return frac(sin(mixed) * 43758.5453);
}

float3 dye(float rung) {
  const float turnover = rung - 6.0 * floor(rung / 6.0);
  if (turnover < 0.5) return ROSE;
  if (turnover - 2.0 * floor(turnover / 2.0) > 0.5) return MINT;
  return BLUE;
}

float course(float along, float rung) {
  const float seat = rung * 1.7;
  const float slow = sin(along * (0.9 + 0.13 * rung) + turn() + seat);
  const float wide = sin(along * 0.37 - turn() * 0.6 + seat * 2.3);
  const float fine = sin(along * 2.6 + turn() * 1.4 + seat * 0.7);
  return SWING * (slow + 0.7 * wide) + SWING * 0.18 * fine;
}

float3 ribbon(float2 flat, float rung) {
  const float rest =
    (rung - (RIBBONS - 1.0) * 0.5) * SPREAD + STAGGER * sin(rung * 4.1);
  const float gap = flat.y - rest - course(flat.x, rung);
  const float span = gap * gap;
  const float breath =
    1.0 - BREATH + BREATH * sin(flat.x * 0.8 + turn() * 0.8 + rung * 2.1);
  const float haze = exp(-span / HAZE) * GLOW;
  const float thread = THREAD / (span + THREAD) * GLINT;
  return dye(rung) * (haze + thread) * breath;
}

float3 sparks(float2 flat) {
  const float2 grid = (flat + time * WAFT * float2(1.0, 0.35)) * SOW;
  const float2 seat = floor(grid);
  const float2 traits = pair(seat + 71.3);
  const float2 toward = (frac(grid) - lerp(0.2, 0.8, pair(seat))) / SOW;
  const float size = FLECK * FLECK * (0.2 + 0.8 * traits.x * traits.x);
  const float glow = size / (dot(toward, toward) + size);
  const float wink = 0.5 + 0.5 * sin(time * WINK + traits.y * TAU);
  return dye(floor(traits.y * 6.0)) * glow * glow * wink * wink * SPARKS;
}

float3 scene(float2 flat) {
  float3 color = lerp(DEEP, FLOOR, flat.y + 0.5);
  for (float rung = 0.0; rung < RIBBONS; rung += 1.0)
    color += ribbon(flat, rung);
  return color + sparks(flat);
}

struct Facet {
  float2 bend;
  float cover;
  float edge;
  float glint;
};

float swivel(float2 seed, float2 traits, float lean) {
  const float beat = time * ROLL * (0.5 + traits.x) + traits.y * 53.0;
  const float2 lot = pair(seed + floor(beat) * 7.31);
  const float flip =
    step(lot.y + 0.0001, FLIPS) * TAU * smoothstep(0.2, 0.8, frac(beat));
  const float rock =
    sin(time * ROLL * TAU * (0.3 + 0.4 * traits.x) + traits.y * TAU);
  return CANT * (lean * 2.0 - 1.0) + TUMBLE * rock + flip;
}

Facet facet(float2 flat) {
  const float2 plane = flat * FACETS;
  const float2 skew = float2(plane.x - plane.y / ROW, plane.y * 2.0 / ROW);
  const float2 cell = floor(skew);
  const float2 part = frac(skew);
  const float upper = step(1.0, part.x + part.y);
  const float2 seed = cell + upper * 0.37;
  const float2 middle = cell + (1.0 + upper) / 3.0;
  const float2 centre =
    float2(middle.x + middle.y * 0.5, middle.y * ROW * 0.5);

  const float2 habits = pair(seed + 19.7);
  const float angle = swivel(seed, pair(seed), habits.y);
  const float heading = habits.x * TAU;
  const float2 axis = float2(cos(heading), sin(heading));
  const float2 across = float2(-axis.y, axis.x);
  const float squash = max(abs(cos(angle)), 0.03);

  const float2 away = plane - centre;
  const float2 laid =
    centre + axis * dot(away, axis) + across * dot(away, across) / squash;
  const float2 held =
    float2(laid.x - laid.y / ROW, laid.y * 2.0 / ROW) - cell;
  const float3 low = float3(held.x, held.y, 1.0 - held.x - held.y);
  const float3 high = float3(1.0 - held.x, 1.0 - held.y, -low.z);
  const float3 weights = lerp(low, high, upper);
  const float inset = min(weights.x, min(weights.y, weights.z)) - SEAM;
  const float soft = fwidth(flat.y) * FACETS * 2.0 / squash;

  Facet glass;
  glass.cover = smoothstep(0.0, soft, inset);
  glass.edge = glass.cover * (1.0 - smoothstep(0.0, 0.07, inset));
  glass.bend = across * sin(angle) * glass.cover;
  const float3 normal = float3(across * sin(angle), abs(cos(angle)));
  const float3 lamp = normalize(float3(0.4, -0.5, 0.75));
  glass.glint = pow(saturate(dot(normal, lamp)), 40.0);
  return glass;
}

float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0)
  : SV_Target {
  const float2 flat = float2((uv.x - 0.5) * aspect, uv.y - 0.5);
  const Facet glass = facet(flat);
  const float2 shift = glass.bend * BEND;

  float3 color = float3(
    scene(flat + shift * (1.0 - PRISM)).r, scene(flat + shift).g,
    scene(flat + shift * (1.0 + PRISM)).b);
  color += glass.cover * glass.glint * GLASS * float3(0.75, 0.85, 1.0);
  color += glass.edge * EDGE * (0.04 + 0.12 * length(glass.bend)) *
           float3(0.6, 0.7, 0.85);

  const float vignette = 1.0 - DIM * dot(flat, flat);
  color *= saturate(vignette);
  color += (toss(position.xy) - 0.5) / 255.0;
  return float4(max(color, 0.0), 1.0);
}
