cbuffer Idle : register(b0, space3) {
  float time;
  float aspect;
  float pad0;
  float pad1;
};

static const float ROW = 1.7320508;
static const float TAU = 6.2831853;

static const float BACK = 0.8692;
static const float FOCAL = 0.3;
static const float TILT = 0.522;
static const float LEAN = -0.1212;
static const float SPIN = -0.0048;
static const float CELLS = 31.22;
static const float MESH = 3.044;
static const float STROKE = 0.016;
static const float LINE = 0.337;
static const float LIFT = 0.691;
static const float WEB = 0.478;
static const float LAMPS = 6.0;
static const float ORBIT = -0.0168;
static const float WANDER = 1.5;
static const float CAP = 0.0;
static const float DEPTH = 0.4215;
static const float INK = 0.1275;
static const float BANDS = 0.3285;
static const float STRANDS = 9.0;
static const float GAP = 0.1664;
static const float WAVE = 0.5;
static const float BLUR = 0.003724;
static const float FLOW = 0.03;
static const float SPARKS = 0.518;
static const float SOW = 39.82;
static const float FLECK = 0.004659;
static const float WINK = 0.846;

static const float TILES = 8.004;
static const float GROUT = 0.0;
static const float KERF = 0.005;
static const float REST = 0.0;
static const float BUSY = 1.0;
static const float TEMPO = 0.0;
static const float SOAK = 0.507;
static const float SHEEN = 0.574;
static const float BURN = 1.314;
static const float SWEEP = 4.0;
static const float FALL = 0.281;
static const float TAIL = 1.0;
static const float CLEAR = 0.096;
static const float CLUMP = 5.088;
static const float SCATTER = 0.545;
static const float FROST = 0.511;
static const float SMEAR = 0.05338;
static const float DRAIN = 0.169;
static const float MERGE = 0.0;
static const float LENS = 0.0;
static const float BEVEL = 0.0;
static const float GLEAM = 0.0;
static const float GLIDE = 0.25;

static const float3 RIM = float3(1.0, 1.0, 1.0);
static const float3 GOLD = float3(1.0, 1.0, 1.0);
static const float3 STEEL = float3(1.0, 1.0, 1.0);
static const float3 PAPER = float3(1.0, 1.0, 1.0);
static const float3 MIST = float3(0.87, 0.95, 0.97);
static const float3 PINK = float3(1.0, 0.859, 0.859);
static const float3 MINT = float3(0.78, 1.0, 0.91);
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

float2 spell(float2 seat, float kind, float share) {
  const float2 traits = pair(seat + kind * 13.7);
  const float beat = time * TEMPO * (0.6 + 0.8 * traits.x) + traits.y * 37.0;
  const float2 lot = pair(seat + floor(beat) * 7.31 + kind * 3.3);
  const float along = frac(beat);
  const float rise = smoothstep(0.0, 0.3, along) * smoothstep(1.0, 0.7, along);
  return float2(step(lot.x + 0.0001, share) * rise, along);
}

float mottle(float2 plane) {
  const float2 cell = floor(plane);
  const float2 part = frac(plane);
  const float2 ease = part * part * (3.0 - 2.0 * part);
  const float upper = lerp(
    pair(cell).x, pair(cell + float2(1.0, 0.0)).x, ease.x);
  const float lower = lerp(
    pair(cell + float2(0.0, 1.0)).x, pair(cell + 1.0).x, ease.x);
  return lerp(upper, lower, ease.y);
}

float absent(float2 seat) {
  const float pace = time * TEMPO;
  const float broad = mottle(seat / CLUMP + pace * float2(0.31, 0.17));
  const float small =
    mottle(seat / (CLUMP * 0.37) - pace * float2(0.23, 0.41) + 9.2);
  const float loose = (pair(seat + 3.9).x - 0.5) * SCATTER;
  const float field = 0.6 * broad + 0.4 * small + loose;
  const float cluster =
    smoothstep(-0.04, 0.04, field - lerp(0.8, 0.2, CLEAR));
  const float single = spell(seat, 3.0, CLEAR * SCATTER).x;
  return saturate(max(cluster, single)) * saturate(CLEAR * 1000.0);
}

float cascade(float2 seat, float2 flat, float wide) {
  const float beat = time * FALL;
  const float column =
    floor((pair(float2(floor(beat), 4.7)).x - 0.5) * aspect * TILES);
  const float head = lerp(-0.7, 0.7 + TAIL * 3.0, saturate(frac(beat) * 2.0));
  const float behind = head - flat.y;
  const float trail =
    smoothstep(-0.03, 0.0, behind) * exp(-max(behind, 0.0) / TAIL);
  const float offset = seat.x + 0.5 * (wide - 1.0) - column;
  return step(abs(offset), 0.5 * wide) * trail;
}

float3 under(float2 flat, float soft) {
  const float3 spot = wall(flat);
  const float2 globe = chart(spot);
  const float2 grid = globe * CELLS;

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
  return saturate(lerp(color, glint.rgb, saturate(glint.a * SPARKS)));
}

float3 frosted(float2 flat, float soft) {
  const float spin = pair(flat * 917.0).x * TAU;
  float3 sum = float3(0.0, 0.0, 0.0);
  for (float tap = 0.0; tap < 8.0; tap += 1.0) {
    const float angle = tap * 2.4 + spin;
    const float2 aside =
      float2(cos(angle), sin(angle)) * sqrt((tap + 0.5) / 8.0) * SMEAR;
    sum += under(flat + aside, soft);
  }
  const float3 blurred = sum / 8.0;
  const float grey = dot(blurred, float3(0.299, 0.587, 0.114));
  return lerp(lerp(blurred, float3(grey, grey, grey), DRAIN), PAPER, 0.12);
}

float3 soaked(float3 color, float amount) {
  const float grey = dot(color, float3(0.299, 0.587, 0.114));
  const float3 rich = saturate(grey + (color - grey) * (1.0 + 4.0 * SOAK));
  return lerp(color, rich, amount);
}

float3 plated(float3 color, float2 local, float2 cast) {
  const float sweep = lerp(-0.4, 1.4, cast.y);
  const float slant = dot(local, float2(0.8, 0.6)) / 1.4 - sweep;
  const float flash = exp(-slant * slant / 0.03);
  const float3 metal =
    lerp(STEEL * (0.94 + 0.06 * local.x), float3(1.0, 1.0, 1.0), flash);
  return lerp(color, color * metal, cast.x * SHEEN);
}

float3 gleamed(float3 color, float2 heart, float2 local, float lot) {
  const float wave =
    sin(dot(heart, float2(2.2, 1.3)) * 3.0 - time * GLIDE + lot * 1.5);
  const float slope = 0.55 + 0.225 * (local.x + local.y);
  return lerp(
    color, PAPER, saturate(pow(saturate(wave), 6.0) * slope * GLEAM));
}

float3 bevelled(float3 color, float2 local, float2 side, float lip) {
  const float facing =
    side.x < side.y ? sign(0.5 - local.x) : sign(0.5 - local.y);
  const float3 raised =
    lerp(color, PAPER, saturate(lip * BEVEL * max(facing, 0.0)));
  return raised * (1.0 - saturate(lip * BEVEL * 0.22 * max(-facing, 0.0)));
}

float3 tiles(float2 flat, float soft, float pixel) {
  const float2 grid = flat * TILES;
  const float wide =
    1.0 + step(pair(floor(grid * 0.5) + 27.4).x + 0.0001, MERGE);
  const float2 seat = floor(grid / wide) * wide;
  const float2 local = frac(grid / wide);
  const float2 side = min(local, 1.0 - local) * wide;
  const float inset = min(side.x, side.y) - GROUT * 0.5;
  const float blunt = pixel * TILES * 1.5;
  const float body = smoothstep(0.0, blunt, inset) * (1.0 - absent(seat));
  const float trim = body * (1.0 - smoothstep(KERF, KERF + blunt, inset));
  const float lip = body * (1.0 - smoothstep(0.0, 0.09, inset));

  const float2 traits = pair(seat + 61.7);
  const float2 seen = flat + (0.5 - local) * wide / TILES * LENS *
                               (0.4 + 1.2 * traits.x) * body;
  float3 color = under(seen, soft);

  const float frost = spell(seat, 4.0, BUSY).x * FROST * body;
  if (frost > 0.001) color = lerp(color, frosted(seen, soft), saturate(frost));
  color = soaked(color, spell(seat, 0.0, BUSY).x * body);
  color = plated(color, local, spell(seat, 1.0, BUSY) * float2(body, 1.0));
  color = lerp(
    color, gleamed(color, (seat + 0.5 * wide) / TILES, local, traits.y),
    body);
  color = bevelled(color, local, side, lip);
  color = lerp(color, RIM, saturate(trim * REST));

  const float halo = body * exp(-max(inset, 0.0) / (KERF * 4.0)) * 0.35;
  const float flicker =
    0.8 + 0.2 * sin(time * 7.0 + seat.x * 40.0 + seat.y * 17.0);
  const float heat = spell(seat, 2.0, BUSY).x * BURN * flicker +
                     cascade(seat, flat, wide) * SWEEP;
  color = lerp(color, GOLD, saturate((trim + halo) * heat));
  return lerp(color, RIM, saturate(trim * (heat - 1.0)));
}

float4 main(float4 position : SV_Position, float2 uv : TEXCOORD0)
  : SV_Target {
  const float2 flat = float2((uv.x - 0.5) * aspect, uv.y - 0.5);
  const float pixel = fwidth(flat.y);
  const float soft = length(fwidth(chart(wall(flat)) * CELLS));
  return float4(saturate(tiles(flat, soft, pixel)), 1.0);
}
