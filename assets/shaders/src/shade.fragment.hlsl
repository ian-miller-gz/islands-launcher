cbuffer Idle : register(b0, space3) {
  float time;
  float aspect;
  float pad0;
  float pad1;
};

static const float RIBBONS = 5.0;
static const float PACE = 0.03;
static const float SPREAD = 0.19;
static const float SWING = 0.085;
static const float HAZE = 0.022;
static const float THREAD = 0.00004;
static const float GLOW = 0.1;
static const float GLINT = 0.22;

static const float3 DEEP = float3(0.016, 0.022, 0.033);
static const float3 FLOOR = float3(0.03, 0.043, 0.06);
static const float3 BLUE = float3(0.36, 0.62, 0.95);
static const float3 MINT = float3(0.38, 0.82, 0.66);
static const float3 ROSE = float3(0.92, 0.56, 0.66);

float turn() { return time * PACE; }

float toss(float2 seed) {
  return frac(sin(dot(seed, float2(127.1, 311.7))) * 43758.5453);
}

float3 dye(float rung) {
  if (rung < 0.5) return ROSE;
  if (rung < 1.5) return MINT;
  if (rung < 2.5) return BLUE;
  if (rung < 3.5) return MINT;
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
    (rung - (RIBBONS - 1.0) * 0.5) * SPREAD + 0.05 * sin(rung * 4.1);
  const float gap = flat.y - rest - course(flat.x, rung);
  const float span = gap * gap;
  const float breath =
    0.6 + 0.4 * sin(flat.x * 0.8 + turn() * 0.8 + rung * 2.1);
  const float haze = exp(-span / HAZE) * GLOW;
  const float thread = THREAD / (span + THREAD) * GLINT;
  return dye(rung) * (haze + thread) * breath;
}

float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0)
  : SV_Target {
  const float2 flat = float2((uv.x - 0.5) * aspect, uv.y - 0.5);

  float3 color = lerp(DEEP, FLOOR, uv.y);
  for (float rung = 0.0; rung < RIBBONS; rung += 1.0)
    color += ribbon(flat, rung);

  const float vignette = 1.0 - 0.45 * dot(flat, flat);
  color *= saturate(vignette);
  color += (toss(position.xy) - 0.5) / 255.0;
  return float4(max(color, 0.0), 1.0);
}
