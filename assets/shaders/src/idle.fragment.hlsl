cbuffer Idle : register(b0, space3) {
  float time;
  float aspect;
  float pad0;
  float pad1;
};

static const float ROW = 1.7320508;
static const float TAU = 6.2831853;

static const float BACK = 0.55;
static const float FOCAL = 0.95;
static const float TILT = 0.25;
static const float LEAN = 0.06;
static const float SPIN = 0.012;
static const float CELLS = 14.0;
static const float MESH = 3.0;
static const float STROKE = 0.016;
static const float LINE = 0.4;
static const float LIFT = 0.4;
static const float WEB = 0.35;
static const float LAMPS = 3.0;
static const float ORBIT = 0.02;
static const float WANDER = 0.35;
static const float CAP = 0.62;
static const float DEPTH = 0.36;
static const float INK = 0.95;
static const float BANDS = 0.0;
static const float STRANDS = 3.0;
static const float GAP = 0.3;
static const float WAVE = 0.1;
static const float BLUR = 0.003;
static const float FLOW = 0.03;
static const float SPARKS = 0.0;
static const float SOW = 10.0;
static const float FLECK = 0.004;
static const float WINK = 0.5;

static const float3 PAPER = float3(1.0, 1.0, 1.0);
static const float3 MIST = float3(0.87, 0.95, 0.97);
static const float3 PINK = float3(1.0, 0.80, 0.87);
static const float3 MINT = float3(0.76, 0.94, 0.84);
static const float3 SKY = float3(0.76, 0.89, 1.0);

float2 wrap(float2 value, float2 span) {
  return value - span * floor(value / span);
}

float2 pair(float2 seed) {
  const float2 mixed = float2(
    dot(seed, float2(127.1, 311.7)), dot(seed, float2(269.5, 183.3)));
  return frac(sin(mixed) * 43758.5453);
}

float reach(float2 local) {
  const float2 mark = abs(local);
  const float corner = dot(mark, normalize(float2(1.0, ROW)));
  return max(corner, mark.x);
}

float2 nearest(float2 plane) {
  const float2 span = float2(1.0, ROW);
  const float2 middle = span * 0.5;
  const float2 even = wrap(plane, span) - middle;
  const float2 odd = wrap(plane - middle, span) - middle;
  return dot(even, even) < dot(odd, odd) ? even : odd;
}

float2 turn(float2 plane, float angle) {
  const float sine = sin(angle);
  const float cosine = cos(angle);
  return mul(float2x2(cosine, sine, -sine, cosine), plane);
}

float rim(float2 grid, float soft) {
  const float inset = 0.5 - reach(nearest(grid));
  return 1.0 - smoothstep(STROKE, STROKE + soft, inset);
}

float3 wall(float2 flat) {
  const float3 eye = float3(0.0, 0.0, -BACK);
  const float3 ray = normalize(float3(flat, FOCAL));
  const float along = dot(eye, ray);
  const float far = sqrt(along * along - (BACK * BACK - 1.0)) - along;
  return eye + ray * far;
}

float2 chart(float3 spot) {
  spot.xy = turn(spot.xy, TILT);
  spot.yz = turn(spot.yz, LEAN);
  const float around = atan2(spot.x, spot.z) + time * SPIN;
  const float up = asin(clamp(spot.y, -1.0, 1.0));
  return float2(around, up);
}

float3 dye(float lamp) {
  const float turnover = lamp - 3.0 * floor(lamp / 3.0);
  if (turnover < 0.5) return PINK;
  if (turnover < 1.5) return MINT;
  return SKY;
}

float3 tone(float strand) {
  const float turnover = strand - 4.0 * floor(strand / 4.0);
  if (turnover < 0.5) return PINK;
  if (turnover > 1.5 && turnover < 2.5) return SKY;
  return MINT;
}

float pool(float3 spot, float lamp) {
  const float angle = lamp * TAU / LAMPS - time * ORBIT;
  const float3 seat = normalize(
    float3(sin(angle), WANDER * sin(angle * 0.5 + lamp * 2.0), cos(angle)));
  const float cap = smoothstep(CAP, 1.0, dot(spot, seat));
  return cap * cap;
}

float band(float2 globe, float strand) {
  const float rest = (strand - (STRANDS - 1.0) * 0.5) * GAP;
  const float slow = sin(globe.x * 1.3 + time * FLOW + strand * 1.7);
  const float wide = sin(globe.x * 0.5 - time * FLOW * 0.6 + strand * 2.3);
  const float gap = globe.y - rest - WAVE * (slow + 0.6 * wide);
  return exp(-gap * gap / BLUR);
}

float4 fleck(float2 globe) {
  const float2 grid = globe * SOW;
  const float2 seat = floor(grid);
  const float2 traits = pair(seat + 71.3);
  const float2 toward = (frac(grid) - lerp(0.2, 0.8, pair(seat))) / SOW;
  const float size = FLECK * FLECK * (0.2 + 0.8 * traits.x * traits.x);
  const float glow = size / (dot(toward, toward) + size);
  const float wink = 0.5 + 0.5 * sin(time * WINK + traits.y * TAU);
  return float4(dye(floor(traits.y * 3.0)), glow * glow * wink * wink);
}

float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0)
  : SV_Target {
  const float2 flat = float2((uv.x - 0.5) * aspect, uv.y - 0.5);
  const float3 spot = wall(flat);
  const float2 globe = chart(spot);
  const float2 grid = globe * CELLS;
  const float soft = length(fwidth(grid));

  float3 stain = float3(0.0, 0.0, 0.0);
  float lit = 0.0;
  for (float lamp = 0.0; lamp < LAMPS; lamp += 1.0) {
    const float cap = pool(spot, lamp);
    stain += cap * (dye(lamp) - PAPER);
    lit += cap;
  }
  lit = saturate(lit);

  float3 color = PAPER + stain * DEPTH;
  for (float strand = 0.0; strand < STRANDS; strand += 1.0)
    color = lerp(color, tone(strand), saturate(band(globe, strand) * BANDS));

  const float3 ink = lerp(MIST, PAPER + stain * INK, lit);
  color = lerp(color, ink, saturate(rim(grid, soft) * (LINE + LIFT * lit)));
  color = lerp(color, PAPER, rim(grid * MESH, soft * MESH) * WEB * lit);

  const float4 glint = fleck(globe);
  color = lerp(color, glint.rgb, saturate(glint.a * SPARKS));
  return float4(saturate(color), 1.0);
}
