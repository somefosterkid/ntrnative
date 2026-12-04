// port/gpu pass C: engine A's compositing at N x, and the screens (docs/gpu.md, G7). OWNED BY G7.
// p09's compositor (vc_compose_line) and p10's display (mode 1, master brightness) on integers: the 2D layers at the DS
// pixel (x / N, y / N), the 3D layer at the N x pixel. Engine A's display modes 0/2/3 and engine B are vcore's 1x lines
// (cSrc1x), nearest. With SMAA the 3D layer goes through SMAA's last pass here (2026-11-02). Out: RGBA8, both screens,
// 256 N x 384 N, the top screen first. Widescreen (docs/widescreen.md; uWide): the 3D layer is (256 + 2 E) N wide with the DS's 256
// columns at E N, the output (256 + 2 E') N with the DS's at E' N; the sides of engine A's top screen are the 3D layer over the
// backdrop composed as a pixel with no BG and no OBJ (the plan's columns 256 and 257, the window mask of the nearest DS column),
// every other side pixel black (vcore p21_scale.c wide_side).
// Two programs (2026-11-04, docs/gpu-cost.md): what the 2D layers decide does not change within a DS pixel, so this file
// with C_PLAN defined works it out once a DS pixel, at 1x, into the plan (cPlan): the picture there without the 3D layer,
// and what the 3D layer's pixel does where it is not transparent. The N x pass reads the plan and the 3D layer. The plan
// is made once a pack: a frame's in-between pictures reuse it.
#ifdef C_PLAN
uniform highp usampler2D cStage; // 256 x 192: x = OBJ pixel, y = BG0 | BG1 << 16, z = BG2 | BG3 << 16 (BGR555 | opaque
                                 // bit 15), w = window mask | bg_on << 8 | bg3d << 12
layout(location = 0) out uvec2 oPlan;
#else
uniform highp usampler2D cPlan;  // 256 x 192, C_PLAN's (c_plan); widescreen: 258 x 192 (columns 256, 257: the sides)
uniform highp usampler2D c3d;    // the 3D layer, RGBA8UI (r6, g6, b6, a5), cScale3d x the DS size
uniform highp usampler2D cSrc1x; // 256 x 384: rows 0-191 engine A's line (when it is not composed), 192-383 engine B's
uniform sampler2D cSmaa;         // SMAA's blending weights (RGBA8, the 3D layer's size) when cSmaaOn is 1
uniform highp usampler2D cCapBank; // the bank BG cCapBg shows, at N x (src/g07_capture.c: R16UI 256 N x 256 N), when cCapBg is set
uniform highp usampler2D cFill;  // widescreen's fill (cWideFill): the 3D layer's rows' bounds a | b << 16, 1 x its height (g06_fill.frag)
layout(location = 0) out vec4 oColor;
#endif
// cScale, cScale3d, cHave3d, cSmaaOn, cCompose, cATop, cObjOn, cPrios, cBld, cEva, cEvb, cEvy, cBackdrop, cHofs, cBright:
// g00_head.glsl's block

const uint CP_OPAQUE = 0x8000u;
const uint CP_SEMI = 1u << 18, CP_BMP = 1u << 19;
const int CK_OBJ = 4, CK_BD = 5;

struct CCand { // a 2D layer's pixel (C_PLAN's)
  int kind;   // 0-3 BG, 4 OBJ, 5 backdrop, -1 none
  uint color; // RGB6
  uint px;    // the OBJ pixel (flags)
};

uint c_rgb6(uint c555) {
  return ((c555 & 31u) << 1) | (((c555 >> 5) & 31u) << 9) | (((c555 >> 10) & 31u) << 17);
}
uint c_mk(int r, int g, int b) { return uint(r) | (uint(g) << 8) | (uint(b) << 16); }
int c_r(uint c) { return int(c & 63u); }
int c_g(uint c) { return int((c >> 8) & 63u); }
int c_b(uint c) { return int((c >> 16) & 63u); }

uint c_blend_alpha(uint c1, uint c2, int eva, int evb) {
  return c_mk(min(63, (c_r(c1) * eva + c_r(c2) * evb + 8) >> 4), min(63, (c_g(c1) * eva + c_g(c2) * evb + 8) >> 4),
              min(63, (c_b(c1) * eva + c_b(c2) * evb + 8) >> 4));
}
uint c_blend_bright(uint c, int evy) {
  int r = c_r(c), g = c_g(c), b = c_b(c);
  return c_mk(r + (((63 - r) * evy + 8) >> 4), g + (((63 - g) * evy + 8) >> 4), b + (((63 - b) * evy + 8) >> 4));
}
uint c_blend_dark(uint c, int evy) {
  int r = c_r(c), g = c_g(c), b = c_b(c);
  return c_mk(r - ((r * evy + 7) >> 4), g - ((g * evy + 7) >> 4), b - ((b * evy + 7) >> 4));
}
uint c_blend_3d(uint c1, uint c2, int a) {
  return c_mk((c_r(c1) * (a + 1) + c_r(c2) * (31 - a) + 16) >> 5, (c_g(c1) * (a + 1) + c_g(c2) * (31 - a) + 16) >> 5,
              (c_b(c1) * (a + 1) + c_b(c2) * (31 - a) + 16) >> 5);
}

// MASTER_BRIGHT (p10): up v + (63 - v) F / 16 rounded down, down v - (v F + 15) / 16
uint c_bright(uint px) {
  uint bm = (cBright >> 14) & 3u;
  int f = min(int(cBright & 31u), 16);
  if ((bm != 1u && bm != 2u) || f == 0) return px;
  int r = c_r(px), g = c_g(px), b = c_b(px);
  if (bm == 1u) return c_mk(r + (((63 - r) * f) >> 4), g + (((63 - g) * f) >> 4), b + (((63 - b) * f) >> 4));
  return c_mk(r - ((r * f + 15) >> 4), g - ((g * f + 15) >> 4), b - ((b * f + 15) >> 4));
}

#ifndef C_PLAN
// the 3D layer's pixel q (N x, its sides included: widescreen's DS 256 start at E N); 0 = transparent. Bits 29-31: the pixel's
// empty part in eighths where antialiasing left it partly covered (4 samples' resolve, SMAA's blending)
uint c_3d_q(ivec2 q) { // (q: on the layer's own grid, cScale3d)
  uvec4 t = cSmaaOn != 0u ? smaa_blend(c3d, cSmaa, q) : texelFetch(c3d, q, 0);
  uint a = t.a & 31u;
  if (a == 0u) return 0u;
  uint m = (uHiPrec & 2u) != 0u ? 255u : 63u; // Color=full: bits 6-7 of each are two fraction bits (g06_post.frag p_out)
  return (t.r & m) | ((t.g & m) << 8) | ((t.b & m) << 16) | (a << 24) | (((t.a >> 5) & 7u) << 29);
}
uint c_3d_at(ivec2 p) {
  return c_3d_q(cScale3d == cScale ? p : ivec2(p.x * cScale3d / cScale, p.y * cScale3d / cScale));
}
// widescreen: c_3d_at in the side strips, with the fill (docs/widescreen.md; vcore p21_scale.c fill_side, the same rule): a pixel
// outside its row's run [a, b) (pass F's cFill) that shows the clear colour or a polygon past the ground's end takes the run's
// pixel mirrored about the run's end (back and forth when the hole is wider than the run), or black; one whose 3D is transparent
// (alpha 0: the 2D behind shows) stays
uint c_3d_side(ivec2 p) {
  ivec2 q = cScale3d == cScale ? p : ivec2(p.x * cScale3d / cScale, p.y * cScale3d / cScale);
  uint l = c_3d_q(q);
  if (l == 0u || cWideFill == 0u) return l;
  uint ab = texelFetch(cFill, ivec2(0, q.y), 0).x;
  int a = int(ab & 0xFFFFu), b = int(ab >> 16);
  if (q.x >= a && q.x < b) return l;
  if (cWideFill == 2u) return 31u << 24;
  int n = b - a, m = (q.x < a ? a - 1 - q.x : q.x - b) % (2 * n);
  m = m < n ? m : 2 * n - 1 - m;
  return c_3d_q(ivec2(q.x < a ? a + m : b - 1 - m, q.y));
}
// the 3D layer at the N x pixel (X, Y) of the DS's 256: the 512 pixel wide BG0, scrolled by BG0HOFS times N (c_3d_at's)
uint c_3d(ivec2 p) {
  if (cHave3d == 0u) return 0u;
  int W = 256 * cScale;
  int pos = p.x + cHofs * cScale; // (p.x + cHofs N) mod 2W: below 3W (p.x < W, cHofs < 512); no division (2W is no power
  if (pos >= 2 * W) pos -= 2 * W;   // of two at N = 3, 5, 6, 7, and an integer division costs ~10% of the pass on Apple GPUs)
  if (pos >= W) return 0u;
  return c_3d_at(ivec2(pos + int(uWide & 0xFFFFu) * cScale, p.y));
}
#endif

#ifdef C_PLAN
CCand c_cand(int slot, uvec4 st, uint objpx) {
  if (slot == 0) return CCand(CK_OBJ, c_rgb6(objpx & 0x7FFFu), objpx);
  int n = slot - 1;
  uint w = n < 2 ? st.y : st.z;
  uint px = (n & 1) == 0 ? (w & 0xFFFFu) : (w >> 16);
  return CCand(n, c_rgb6(px & 0x7FFFu), px);
}

// BLDCNT's effect on the top layer over the one beneath (kind k2, -1 none) where neither is the 3D layer's: 1 alpha
// blending with the weights wa, wb; 2 brightness up, 3 down (EVY); 0 none
uint c_effect(CCand top, int k2, bool fx, out int wa, out int wb) {
  bool tgt1 = ((cBld >> uint(top.kind)) & 1u) != 0u;
  bool tgt2 = k2 >= 0 && ((cBld >> uint(8 + k2)) & 1u) != 0u;
  uint mode = (cBld >> 6) & 3u;
  bool semi = top.kind == CK_OBJ && (top.px & (CP_SEMI | CP_BMP)) != 0u;
  wa = cEva;
  wb = cEvb;
  if (semi && tgt2) {
    if ((top.px & CP_BMP) != 0u) {
      int a = int((top.px >> 24) & 15u);
      wa = a + 1;
      wb = 16 - (a + 1);
    }
    return 1u;
  }
  if (!(fx && tgt1)) return 0u;
  if (mode == 1u) return tgt2 ? 1u : 0u;
  return mode;
}
uint c_apply(uint e, uint top, uint sec, int wa, int wb) {
  if (e == 1u) return c_blend_alpha(top, sec, wa, wb);
  if (e == 2u) return c_blend_bright(top, cEvy);
  if (e == 3u) return c_blend_dark(top, cEvy);
  return top;
}

// The plan of the DS pixel d (RG32UI). x: bits 0-23 the picture without the 3D layer (RGB6, master brightness applied),
// 24-25 what the 3D layer does where it is not transparent: 0 nothing (not a candidate, below the top two, or covered by
// a 2D layer that does not blend with it), 1 it is the top layer, 2 it is the second. y for 1: bits 0-23 the layer beneath
// it (RGB6), 24-25 2 or 3 brightness up or down on the 3D, 1 the 3D blended with the layer beneath by its alpha (else it
// is drawn opaque: an antialiased edge then shows x's picture in its empty part). y for 2: alpha blending of the top layer
// (bits 0-23) with the 3D, 24-25 = 1, 26-30 the top's weight, x's 26-30 the 3D's; else bits 0-23 the picture.
// A captured bank shown as BG cCapBg (docs/gpu.md "Display capture"), when it is the top layer: x bit 31 for 0 and 1 where x's
// picture is that BG as it is or brightened / darkened (BLDCNT; bits 29-30: 0, 2 or 3), y bit 31 for 1 (it is the layer beneath
// the 3D). The N x pass reads those from the bank's N x texture (c_capbg); a 2D alpha blend with it stays 1x.
void main() {
  ivec2 d = ivec2(gl_FragCoord.xy);
  bool side = d.x >= 256; // widescreen: columns 256 and 257 plan the left and the right side (main's comment at the top)
  uvec4 st = texelFetch(cStage, side ? ivec2(d.x == 256 ? 0 : 255, d.y) : d, 0);
  if (side) {
    uint sbg = uWide >> 28; // the BGs that go on past the edge column as its pixel (SIM_SetWideSideBg)
    if (((st.w >> 12) & 1u) == 0u && sbg == 0u) { // no 3D layer on this line, no BG to continue: black sides
      oPlan = uvec2(0u);
      return;
    }
    uvec4 e = st;
    st.x = 0u; // no OBJ, no other BG pixel there
    st.y = ((sbg & 1u) != 0u ? e.y & 0xFFFFu : 0u) | ((sbg & 2u) != 0u ? e.y & 0xFFFF0000u : 0u);
    st.z = ((sbg & 4u) != 0u ? e.z & 0xFFFFu : 0u) | ((sbg & 8u) != 0u ? e.z & 0xFFFF0000u : 0u);
  }
  uint mask = st.w & 0xFFu;
  uint bgon = (st.w >> 8) & 15u;
  bool bg3d = ((st.w >> 12) & 1u) != 0u, fx = (mask & 32u) != 0u;
  uint objpx = (cObjOn != 0u && (mask & 16u) != 0u) ? st.x : 0u;
  int k1 = 99, k2 = 99, k3d = 99; // the top two 2D layers' keys (priority, then OBJ before BG0-3), the 3D layer's
  if ((objpx & CP_OPAQUE) != 0u && !((objpx & CP_BMP) != 0u && ((objpx >> 24) & 15u) == 0u))
    k1 = int((objpx >> 16) & 3u) * 8;
  for (int n = 0; n < 4; n++) {
    if (((bgon >> uint(n)) & 1u) == 0u || (mask & (1u << uint(n))) == 0u) continue;
    int k = int((cPrios >> uint(2 * n)) & 3u) * 8 + n + 1;
    if (n == 0 && bg3d) {
      k3d = k;
      continue;
    }
    uint w = n < 2 ? st.y : st.z;
    uint px = (n & 1) == 0 ? (w & 0xFFFFu) : (w >> 16);
    if ((px & CP_OPAQUE) == 0u) continue;
    if (k < k1) { k2 = k1; k1 = k; }
    else if (k < k2) k2 = k;
  }
  CCand bd = CCand(CK_BD, cBackdrop, 0u);
  // if/else, not ?: : GLSL ES 3.00 lets a compiler refuse ?: on a struct (ANGLE and SwiftShader do; docs/gpu-compat.md)
  CCand top = bd, sec = CCand(-1, 0u, 0u);
  if (k1 < 99) top = c_cand(k1 & 7, st, objpx);
  if (k2 < 99) sec = c_cand(k2 & 7, st, objpx);
  else if (k1 < 99) sec = bd;
  int wa, wb;
  uint e0 = c_effect(top, sec.kind, fx, wa, wb);
  uint c0 = c_bright(c_apply(e0, top.color, sec.color, wa, wb));
  bool cap = cCapBg != 0u && top.kind == int(cCapBg);
  uint capx = cap && e0 != 1u ? 0x80000000u | (e0 << 29) : 0u;
  uvec2 o = uvec2(c0 | capx, 0u);
  if (k3d < k1) { // the 3D on top of `top`
    bool t2 = ((cBld >> uint(8 + top.kind)) & 1u) != 0u;
    uint e = t2 ? 1u : c_effect(CCand(0, 0u, 0u), -1, fx, wa, wb);
    o = uvec2(c0 | (1u << 24) | capx, top.color | (e << 24) | (cap ? 0x80000000u : 0u));
  } else if (k3d < k2) { // the 3D beneath `top`
    uint e = c_effect(top, 0, fx, wa, wb);
    if (e == 1u) o = uvec2(c0 | (2u << 24) | (uint(wb) << 26), top.color | (1u << 24) | (uint(wa) << 26));
    else {
      uint c = c_bright(c_apply(e, top.color, 0u, wa, wb));
      if (c != c0) o = uvec2(c0 | (2u << 24), c);
    }
  }
  oPlan = o;
}
#else
// the plan pl of DS pixel d with the colours it flagged as BG cCapBg's (x, y bit 31) taken from the bank's N x texel at the N x
// pixel q, in the rows cCapY0 .. cCapY1 - 1 (the others, and a transparent texel, keep the DS pixel's)
uvec2 c_capbg(uvec2 pl, ivec2 d, ivec2 q) {
  if (((pl.x | pl.y) & 0x80000000u) == 0u || d.y < cCapY0 || d.y >= cCapY1) return pl;
  int N = cScale;
  uint v = texelFetch(cCapBank, ivec2(((d.x + cCapOx) & 255) * N + q.x - d.x * N, (d.y + cCapOy) * N + q.y - d.y * N), 0).r;
  if ((v & 0x8000u) == 0u) return pl;
  uint c = c_rgb6(v);
  if ((pl.x & 0x80000000u) != 0u) {
    uint e = (pl.x >> 29) & 3u;
    pl.x = (pl.x & 0xFF000000u) | c_bright(e == 2u ? c_blend_bright(c, cEvy) : e == 3u ? c_blend_dark(c, cEvy) : c);
  }
  if ((pl.y & 0x80000000u) != 0u) pl.y = (pl.y & 0xFF000000u) | c;
  return pl;
}

// a plan pl's pixel with the 3D layer's pixel l3d (c_3d's; read only where the plan's rank is not 0)
uint c_planned3(uvec2 pl, uint l3d) {
  uint c0 = pl.x & 0xFFFFFFu, rank = (pl.x >> 24) & 3u;
  if (rank == 0u) return c0;
  int a = int((l3d >> 24) & 31u);
  if (a == 0) return c0;
  uint t = l3d & 0xFFFFFFu, s = pl.y & 0xFFFFFFu, e = (pl.y >> 24) & 3u;
  if (rank == 2u) return e == 1u ? c_bright(c_blend_alpha(s, t, int(pl.y >> 26), int(pl.x >> 26))) : s;
  if (e == 1u) return c_bright(c_blend_3d(t, s, a));
  uint c = c_bright(e == 2u ? c_blend_bright(t, cEvy) : e == 3u ? c_blend_dark(t, cEvy) : t);
  int k = int(l3d >> 29);
  if (k != 0)
    c = c_mk((c_r(c) * (8 - k) + c_r(c0) * k + 4) >> 3, (c_g(c) * (8 - k) + c_g(c0) * k + 4) >> 3,
             (c_b(c) * (8 - k) + c_b(c0) * k + 4) >> 3);
  return c;
}

uvec3 c_v8(uint c) {
  uint r = c & 63u, g = (c >> 8) & 63u, b = (c >> 16) & 63u;
  uvec3 v = uvec3((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4));
  // Color=full: the 3D pixel's fraction bits (c_3d; only a 3D pixel shown as it is keeps them, the blends drop them) add their
  // quarter steps; with none, the DS's 6-bit value as before
  return (uHiPrec & 2u) != 0u ? min(v + ((uvec3(c, c >> 8, c >> 16) >> 6) & 3u), uvec3(255u)) : v;
}

// widescreen: the output's pixel p outside the DS's 256 columns (q: within its screen, q.x < 0 left, >= 256 N right). Engine A's
// top screen: its line's side plan (column 256 or 257) with the 3D layer's pixel at p.x (the 3D's sides are not scrolled by
// BG0HOFS, as vcore's); anything else black
vec4 c_side(ivec2 p, ivec2 q, bool topHalf) {
  if (!topHalf || cATop == 0u || cCompose == 0u) return vec4(0.0, 0.0, 0.0, 1.0);
  int dy = int((float(q.y) + 0.5) / float(cScale)); // (main's division)
  uvec2 pl = texelFetch(cPlan, ivec2(q.x < 0 ? 256 : 257, dy), 0).xy;
  uint l3d = ((pl.x >> 24) & 3u) != 0u && cHave3d != 0u ? c_3d_side(ivec2(p.x + (int(uWide & 0xFFFFu) - int((uWide >> 16) & 0xFFFu)) * cScale, q.y)) : 0u;
  return vec4(vec3(c_v8(c_planned3(pl, l3d))) / 255.0, 1.0);
}

// the N x pixel q of engine A's screen (DS pixel d) from the plan and the 3D layer
uint c_planned(ivec2 d, ivec2 q) {
  uvec2 pl = texelFetch(cPlan, d, 0).xy;
  if (cCapBg != 0u) pl = c_capbg(pl, d, q);
  uint c0 = pl.x & 0xFFFFFFu, rank = (pl.x >> 24) & 3u;
  if (rank == 0u) return c0;
  uint l3d = c_3d(q);
  int a = int((l3d >> 24) & 31u);
  if (a == 0) return c0;
  uint t = l3d & 0xFFFFFFu, s = pl.y & 0xFFFFFFu, e = (pl.y >> 24) & 3u;
  if (rank == 2u) return e == 1u ? c_bright(c_blend_alpha(s, t, int(pl.y >> 26), int(pl.x >> 26))) : s;
  if (e == 1u) return c_bright(c_blend_3d(t, s, a));
  uint c = c_bright(e == 2u ? c_blend_bright(t, cEvy) : e == 3u ? c_blend_dark(t, cEvy) : t);
  int k = int(l3d >> 29);
  // an antialiased 3D edge drawn opaque over the 2D: its empty part shows the picture without the 3D there, as the DS's own
  // 3D-over-2D blending would (else the silhouette grows by the partly covered pixels)
  if (k != 0)
    c = c_mk((c_r(c) * (8 - k) + c_r(c0) * k + 4) >> 3, (c_g(c) * (8 - k) + c_g(c0) * k + 4) >> 3,
             (c_b(c) * (8 - k) + c_b(c0) * k + 4) >> 3);
  return c;
}

#ifndef UP
void main() {
  ivec2 p = ivec2(gl_FragCoord.xy);
  int N = cScale, sh = 192 * N;
  bool topHalf = p.y < sh;
  ivec2 q = ivec2(p.x - int((uWide >> 16) & 0xFFFu) * N, topHalf ? p.y : p.y - sh); // the pixel within its screen
  if (q.x < 0 || q.x >= 256 * N) { // widescreen's sides
    oColor = c_side(p, q, topHalf);
    return;
  }
  // q / N without an integer division (a third of the pass on Apple GPUs): (q + 1/2) / N lies at least 1 / 2N from the
  // next integer, far beyond the float quotient's error at these sizes
  ivec2 d = ivec2((vec2(q) + 0.5) / float(N));
  bool isA = topHalf == (cATop != 0u);
  uint c = isA && cCompose != 0u ? c_planned(d, q) : texelFetch(cSrc1x, ivec2(d.x, d.y + (isA ? 0 : 192)), 0).r;
  uint r = c & 63u, g = (c >> 8) & 63u, b = (c >> 16) & 63u;
  uvec3 v8 = uvec3((r << 2) | (r >> 4), (g << 2) | (g >> 4), (b << 2) | (b >> 4));
  if ((uHiPrec & 2u) != 0u) v8 = min(v8 + ((uvec3(c, c >> 8, c >> 16) >> 6) & 3u), uvec3(255u)); // (c_v8)
  oColor = vec4(vec3(v8) / 255.0, 1.0);
}
#endif // UP
#ifdef UP
// A 2D filter's N x pass (g11_up.glsl): the style's up_pick says which DS pixel(s) the N x pixel shows; each is finished
// as c_planned does, with the 3D layer read once, at the N x pixel q. (Off's program above stays as it was: tools/gpu_msl.py
// leaves the UP blocks out of the non-UP programs' text.)
uniform highp usampler2D cUpInfo; // 256 x 384 RGBA32UI: g11_up.frag's, engine order (rows 0-191 engine A, 192-383 B)

// (c_planned3, c_v8: above, with the Off program's)

// the N x pixel q (DS pixel d, sub-pixel centre f in 1 / 2N steps) of engine A (isA) or B: the pick's candidates, mixed in
// 8 bits by w / 64 (deterministic integers)
uvec3 up_apply(ivec2 d, ivec2 q, ivec2 f, bool isA) {
  int y0 = isA ? 0 : 192;
  UpPick k = up_pick(texelFetch(cUpInfo, ivec2(d.x, d.y + y0), 0), f, cScale);
  ivec2 dA = clamp(d + k.dA, ivec2(0), ivec2(255, 191)), dB = clamp(d + k.dB, ivec2(0), ivec2(255, 191));
  uint cA, cB;
  if (isA && cCompose != 0u) {
    uvec2 plA = texelFetch(cPlan, dA, 0).xy, plB = k.w != 0 ? texelFetch(cPlan, dB, 0).xy : plA;
    if (cCapBg != 0u) { // (the bank's N x texel where the pick is the pixel's own DS pixel)
      if (dA == d) plA = c_capbg(plA, d, q);
      if (k.w != 0 && dB == d) plB = c_capbg(plB, d, q);
    }
    uint l3d = ((plA.x | plB.x) & (3u << 24)) != 0u ? c_3d(q) : 0u; // (as c_planned: the 3D only where it can show)
    cA = c_planned3(plA, l3d);
    cB = k.w != 0 ? c_planned3(plB, l3d) : cA;
  } else {
    cA = texelFetch(cSrc1x, ivec2(dA.x, dA.y + y0), 0).r;
    cB = k.w != 0 ? texelFetch(cSrc1x, ivec2(dB.x, dB.y + y0), 0).r : cA;
  }
  uvec3 v = c_v8(cA);
  if (k.w != 0) v = (v * uint(64 - k.w) + c_v8(cB) * uint(k.w) + 32u) >> 6;
  return v;
}

void main() {
  ivec2 p = ivec2(gl_FragCoord.xy);
  int N = cScale, sh = 192 * N;
  bool topHalf = p.y < sh;
  ivec2 q = ivec2(p.x - int((uWide >> 16) & 0xFFFu) * N, topHalf ? p.y : p.y - sh);
  if (q.x < 0 || q.x >= 256 * N) { // widescreen's sides (as Off's main)
    oColor = c_side(p, q, topHalf);
    return;
  }
  ivec2 d = ivec2((vec2(q) + 0.5) / float(N)); // (as Off's main)
  bool isA = topHalf == (cATop != 0u);
  uvec3 v8 = up_apply(d, q, 2 * (q - d * N) + 1, isA);
  oColor = vec4(vec3(v8) / 255.0, 1.0);
}
#endif // UP
#endif
