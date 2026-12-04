cbuffer Idle : register(b0, space3) {
  float time;
  float aspect;
  float pad0;
  float pad1;
};

static const float ROW = 1.7320508;
static const float NEAR = 25.0;
static const float FAR = 85.0;
static const float PASSES = 8.0;
static const float SWELL = 0.0015;
static const float SWAY = 0.15;
static const float PACE = 0.6;
static const float CRAWL = 0.22;
static const float CREEP = 0.07;
static const float DEPTH = 0.3;
static const float ETCH = 0.55;
static const float GRAIN = 0.6;

static const float3 PAPER = float3(1.0, 1.0, 1.0);
static const float3 PINK = float3(1.0, 0.80, 0.87);
static const float3 MINT = float3(0.76, 0.94, 0.84);
static const float3 SKY = float3(0.76, 0.89, 1.0);

float beat() { return time * PACE; }

float2 wrap(float2 value, float2 span) {
  return value - span * floor(value / span);
}

float fade(float value, float span) {
  return smoothstep(0.0, span, span - value);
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

float rim(float2 grid) {
  const float edge = reach(nearest(grid));
  return smoothstep(0.45, 0.51, edge) - smoothstep(0.48, 0.51, edge);
}

float2 ripple(float2 plane) {
  const float phase = beat() * 0.5;
  for (float rung = 1.0; rung < PASSES; rung += 1.0) {
    const float span = rung * rung;
    const float2 wave = sin(plane * span + phase);
    plane.y += SWELL * wave.x * wave.y;
    plane.x += SWELL * sin(plane.y * span + phase) * wave.x;
  }
  return plane;
}

float sway(float period, float lift) {
  return (sin(beat() / period) * lift + lift) * SWAY;
}

float2 lamp() {
  return float2(0.5 + sin(beat() * 0.2) * 0.9, 0.5 + cos(beat() * 0.8) * 0.1);
}

float drift(float2 plane) {
  const float across =
    sin(plane.x * 1.5 + 1.3 * sin(plane.y * 1.7 + beat() * 0.05));
  const float along =
    sin(plane.y * 2.0 + 1.1 * sin(plane.x * 1.3 - beat() * 0.035) + 2.0);
  return 0.5 + 0.5 * sin(1.4 * across + 1.4 * along);
}

float3 wash(float place) {
  const float pink = 1.0 - smoothstep(0.0, 0.3, place);
  const float mint =
    smoothstep(0.25, 0.5, place) * (1.0 - smoothstep(0.5, 0.75, place));
  const float sky = smoothstep(0.7, 1.0, place);
  return PAPER + pink * (PINK - PAPER) + mint * (MINT - PAPER) +
         sky * (SKY - PAPER);
}

float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0)
  : SV_Target {
  const float2 flat = float2((uv.x - 0.5) * aspect, uv.y - 0.5);
  const float2 plane = ripple(flat);

  const float3 tint = wash(drift(plane));
  const float2 toward = lamp() - plane;
  const float falloff = fade(length(toward), 1.8);
  const float band = fade(abs(0.015 * toward.x + toward.y), 0.8);
  const float sheen = band * falloff;

  float3 color = lerp(PAPER, tint, DEPTH * (1.0 - 0.6 * sheen));

  const float2 walk = float2(beat(), 0.0);
  const float2 near = turn(plane * NEAR, sway(10.0, 0.15)) + walk * CRAWL;
  const float2 far = turn(flat * FAR, sway(20.0, 0.35)) - walk * CREEP;
  color = lerp(color, tint, rim(near) * ETCH * (0.35 + 0.65 * falloff));
  color = lerp(color, PAPER, rim(far) * GRAIN);
  return float4(color, 1.0);
}
