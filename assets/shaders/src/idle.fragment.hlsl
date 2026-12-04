cbuffer Idle : register(b0, space3) {
  float time;
  float aspect;
  float pad0;
  float pad1;
};

static const float ROW = 1.7320508;
static const float BACK = 0.55;
static const float FOCAL = 0.95;
static const float TILT = 0.25;
static const float LEAN = 0.06;
static const float SPIN = 0.012;
static const float ORBIT = 0.02;
static const float CELLS = 14.0;
static const float MESH = 3.0;
static const float STROKE = 0.016;
static const float LAMPS = 3.0;
static const float CAP = 0.62;
static const float DEPTH = 0.36;
static const float THIRD = 2.0943951;

static const float3 PAPER = float3(1.0, 1.0, 1.0);
static const float3 MIST = float3(0.87, 0.95, 0.97);
static const float3 PINK = float3(1.0, 0.80, 0.87);
static const float3 MINT = float3(0.76, 0.94, 0.84);
static const float3 SKY = float3(0.76, 0.89, 1.0);

float2 wrap(float2 value, float2 span) {
  return value - span * floor(value / span);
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
  return float2(around, up) * CELLS;
}

float3 dye(float lamp) {
  if (lamp < 0.5) return PINK;
  if (lamp < 1.5) return MINT;
  return SKY;
}

float pool(float3 spot, float lamp) {
  const float angle = lamp * THIRD - time * ORBIT;
  const float3 seat = normalize(
    float3(sin(angle), 0.35 * sin(angle * 0.5 + lamp * 2.0), cos(angle)));
  const float cap = smoothstep(CAP, 1.0, dot(spot, seat));
  return cap * cap;
}

float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0)
  : SV_Target {
  const float2 flat = float2((uv.x - 0.5) * aspect, uv.y - 0.5);
  const float3 spot = wall(flat);
  const float2 grid = chart(spot);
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
  const float3 ink = lerp(MIST, PAPER + stain * 0.95, lit);
  color = lerp(color, ink, rim(grid, soft) * (0.4 + 0.4 * lit));
  color = lerp(color, PAPER, rim(grid * MESH, soft * MESH) * 0.35 * lit);
  return float4(saturate(color), 1.0);
}
