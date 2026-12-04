/* port/vcore piece 21's unit tests: the 3D at N x (docs/vcore.md, "vcore at N x"). OWNED BY PIECE 21.
 * Run: build/vcore/vcore_tests p21. A frame goes through the real pipeline (the geometry commands, p16's walk on the N x
 * grid, the picture): engine A shows BG0 = the 3D in display mode 1 on the top screen, backdrop black. Expected pixels are
 * worked by hand from GBATEK 44 (screen_x = (x + w) * width / 2w, y from the top) and 51 (an opaque polygon leaves out its
 * right and bottom edges). */
#include "vct.h"

#include <string.h>

#define ONE 0x1000

static VCoreState *frame3d(int scale) {
  VCoreState *s = vct_state();
  vct_eng32(s, VC_ENG_A, VC_REG_DISPCNT, 0x00010108u); /* display mode 1, BG0 on, BG0 is the 3D */
  vct_eng32(s, VC_ENG_B, VC_REG_DISPCNT, 0x00010000u); /* engine B: display mode 1, nothing on: the backdrop */
  vct_io16(s, VC_REG_POWCNT1, 0x820F);                 /* both engines and the 3D on, engine A on the top screen */
  vct_io16(s, VC_REG_CLEAR_DEPTH, 0x7FFF);            /* the rear plane at the far end: polygons pass the depth test */
  vcore_set_scale(s, scale);
  return s;
}
static void gx(VCoreState *s, u32 op, u32 a, u32 b, u32 c) {
  u32 p[3] = {a, b, c};
  vct_gx(s, op, op == VC_OP_END_VTXS ? 0 : 1, p);
}
static void v16(VCoreState *s, int x, int y, int z) {
  u32 p[2] = {(u32)(x & 0xFFFF) | (u32)(y & 0xFFFF) << 16, (u32)(z & 0xFFFF)};
  vct_gx(s, VC_OP_VTX_16, 2, p);
}
static void begin_poly(VCoreState *s, u32 attr, int type) {
  gx(s, VC_OP_POLYGON_ATTR, attr, 0, 0);
  gx(s, VC_OP_COLOR, 0x7FFF, 0, 0);
  gx(s, VC_OP_BEGIN_VTXS, (u32)type, 0, 0);
}
static void end_frame(VCoreState *s) {
  gx(s, VC_OP_END_VTXS, 0, 0, 0);
  gx(s, VC_OP_SWAP_BUFFERS, 0, 0, 0);
}
static u32 px(const uint8_t *pic, int w, int x, int y) {
  const uint8_t *p = pic + ((size_t)y * w + x) * 4;
  return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16;
}

/* a white quad (-0.5..0.5) lands on DS pixels x 64..191, y 48..143 (right and bottom dropped); at 3x on x 192..575, y 144..431 */
VCT_TEST(p21_quad_grid) {
  VCoreState *s = frame3d(3);
  begin_poly(s, 0x001F00C0, 1);
  v16(s, -ONE / 2, ONE / 2, 0);
  v16(s, -ONE / 2, -ONE / 2, 0);
  v16(s, ONE / 2, -ONE / 2, 0);
  v16(s, ONE / 2, ONE / 2, 0);
  end_frame(s);
  vcore_render(s);
  int w = 0, h = 0;
  const uint8_t *pic = vcore_picture(s, &w, &h);
  VCT_CHECK(pic != NULL);
  VCT_EQ(w, 768);
  VCT_EQ(h, 1152);
  const u32 white = 0xFFFFFF, black = 0;
  VCT_EQ(px(pic, w, 192, 144), white);
  VCT_EQ(px(pic, w, 575, 431), white);
  VCT_EQ(px(pic, w, 191, 144), black);
  VCT_EQ(px(pic, w, 192, 143), black);
  VCT_EQ(px(pic, w, 576, 300), black); /* the dropped right edge: one N x pixel */
  VCT_EQ(px(pic, w, 300, 432), black); /* the dropped bottom edge */
  VCT_EQ(px(pic, w, 576, 431), black);
  /* the bottom screen (engine B, blank) is black */
  VCT_EQ(px(pic, w, 300, 576 + 300), black);
}

/* a triangle that collapses to one DS pixel (POLYGON_ATTR bit 13 and DISP_1DOT_DEPTH show it) is an N x N block at 1x scaled: DS pixel
 * (136, 90) (x = y = 0x100: (0x100 + 0x1000) * 256 / 0x2000, (0x1000 - 0x100) * 192 / 0x2000) at 3x is x 408..410, y 270..272 */
VCT_TEST(p21_dot_block) {
  VCoreState *s = frame3d(3);
  vct_io16(s, VC_REG_DISP_1DOT_DEPTH, 0x7FFF); /* the polygon is shown: bit 13 and w <= this (GBATEK 35) */
  begin_poly(s, 0x001F20C0, 0);
  v16(s, 0x100, 0x100, 0);
  v16(s, 0x100, 0x100, 0);
  v16(s, 0x100, 0x100, 0);
  end_frame(s);
  vcore_render(s);
  int w = 0, h = 0;
  const uint8_t *pic = vcore_picture(s, &w, &h);
  VCT_CHECK(pic != NULL);
  const u32 white = 0xFFFFFF;
  for (int j = 0; j < 3; j++)
    for (int i = 0; i < 3; i++) VCT_EQ(px(pic, w, 408 + i, 270 + j), white);
  VCT_EQ(px(pic, w, 407, 270), 0);
  VCT_EQ(px(pic, w, 411, 271), 0);
  VCT_EQ(px(pic, w, 409, 269), 0);
  VCT_EQ(px(pic, w, 409, 273), 0);
  /* Dot=fine: one N x pixel (the vertex's own position on the N x grid) */
  vcore_set_options(s, 1, 0, 0);
  vcore_render(s);
  pic = vcore_picture(s, &w, &h);
  int white_px = 0;
  for (int y = 262; y < 282; y++)
    for (int x = 400; x < 420; x++)
      if (px(pic, w, x, y) == white) white_px++;
  VCT_EQ(white_px, 1);
}

/* the N path forced at scale 1 draws the 1x core's picture */
VCT_TEST(p21_scale1_equals_1x) {
  VCoreState *a = frame3d(1), *b = frame3d(1);
  VCoreState *both[2] = {a, b};
  for (int k = 0; k < 2; k++) {
    VCoreState *s = both[k];
    begin_poly(s, 0x001F00C0, 0);
    v16(s, -ONE / 3, ONE / 2, 0);
    v16(s, -ONE / 2, -ONE / 3, 0);
    v16(s, ONE / 2, -ONE / 7, 0);
    end_frame(s);
  }
  vcore_render(a);
  b->p21.force_n = 1;
  vcore_render(b);
  int w = 0, h = 0;
  const uint8_t *pic = vcore_picture(b, &w, &h);
  VCT_CHECK(pic != NULL);
  VCT_EQ(w, 256);
  VCT_EQ(h, 384);
  uint8_t ref[256 * 384 * 4];
  vcore_frame_rgba(a, ref);
  VCT_CHECK(memcmp(ref, pic, sizeof ref) == 0);
}

/* antialiasing over a mesh (GBATEK 51 "Polygon Size": with antialiasing on, polygons are rendered at full size with all edges
 * included, so connected polygons overlap on their shared edges): a diamond, corners (+-0.5, 0) and (0, +-0.5) (DS x 64..192,
 * y 48..144), of four triangles fanned around an off-centre point. step 0: all white at one depth, so no inner edge pixel has a
 * 4-neighbour behind it (the 3D VS of Gen 5's rival intro is such a mesh). step 1: the odd triangles red and one vertex z LSB
 * deeper (depth 0x800 more): every inner edge is a depth step. BLDCNT blends the 3D layer's alpha over the black backdrop.
 * Counted in the picture, by each pixel's distance d (DS pixels) from the diamond's outline:
 *   holes  d >= 2 inside, red not full: the backdrop shows through the mesh
 *   ring   |d| <= 1, neither white nor black: the outline's pixels partially covered (blended with the clear plane, alpha 0)
 *   pink   d >= 2 inside, red full and green between: a white edge pixel blended with the red triangle behind it */
typedef struct { int holes, ring, pink; } MeshCount;
static double mesh_d(int x, int y, int scale) { /* the distance from the outline in DS pixels, > 0 inside */
  double fx = (x + 0.5) / scale - 128, fy = (y + 0.5) / scale - 96;
  return (1 - (fx < 0 ? -fx : fx) / 64 - (fy < 0 ? -fy : fy) / 48) * 38.4; /* 38.4 = 64 * 48 / 80 */
}
#define MESH_MAX (768 * 1152 * 4)
static MeshCount aa_mesh(int scale, int aa, int step, const char *emit, uint8_t *keep) {
  MeshCount m = {-1, -1, -1};
  VCoreState *s = frame3d(scale);
  vct_io16(s, VC_REG_DISP3DCNT, 1 << 4);              /* antialiasing on */
  vct_eng16(s, VC_ENG_A, VC_REG_BLDCNT, 0x2041);      /* BG0 (the 3D) over the backdrop: its alpha blends (GBATEK 55) */
  vcore_set_aa(s, aa);
  static const int cx = ONE / 10, cy = ONE / 20, cor[5][2] = {{0, -ONE / 2}, {ONE / 2, 0}, {0, ONE / 2}, {-ONE / 2, 0},
                                                               {0, -ONE / 2}};
  begin_poly(s, 0x001F00C0, 0);
  for (int t = 0; t < 4; t++) {
    int odd = step && (t & 1);
    gx(s, VC_OP_COLOR, odd ? 0x001F : 0x7FFF, 0, 0);
    v16(s, cx, cy, odd);
    v16(s, cor[t][0], cor[t][1], odd);
    v16(s, cor[t + 1][0], cor[t + 1][1], odd);
  }
  end_frame(s);
  if (emit != NULL) vct_emit(s, emit);
  vcore_render(s);
  int w = 256, h = 384;
  static uint8_t ds[256 * 384 * 4];
  const uint8_t *pic = ds;
  if (scale == 1 && aa == 1) vcore_frame_rgba(s, ds); /* the 1x core (p19) */
  else pic = vcore_picture(s, &w, &h);              /* the N x path (p21) */
  if (pic == NULL || (size_t)w * h * 4 > MESH_MAX) return m;
  if (keep != NULL) memcpy(keep, pic, (size_t)w * h * 4);
  m.holes = m.ring = m.pink = 0;
  for (int y = 0; y < 192 * scale; y++)
    for (int x = 0; x < w; x++) {
      double d = mesh_d(x, y, scale);
      u32 c = px(pic, w, x, y), r = c & 0xFF, g = (c >> 8) & 0xFF;
      if (d >= 2) {
        m.holes += r != 0xFF;
        m.pink += r == 0xFF && g > 0 && g < 0xFF;
      } else if (d >= -1 && d <= 1)
        m.ring += c != 0xFFFFFF && c != 0x0000FF && c != 0; /* not white, red or black */
    }
  return m;
}
/* 1x, 3x, 3x with 4 samples. The bound: each of the outline's 96 DS rows crosses it twice, on a diagonal, where the pixel is
 * partially covered; at least one per row (N x row) is asked, half the crossings (each case's count is well above it). An
 * antialiasing that stopped blending outer edges leaves none. */
static const int mesh_cfg[3][2] = {{1, 1}, {3, 1}, {3, 2}};
VCT_TEST(p21_aa_flat_mesh) {
  int was = vc_aa_inner;
  for (int i = 0; i < 3; i++) {
    int n = mesh_cfg[i][0];
    vc_aa_inner = 1;
    MeshCount m = aa_mesh(n, mesh_cfg[i][1], 0, i == 0 ? "p21_aa_flat_mesh" : NULL, NULL);
    VCT_EQ(m.holes, 0);                    /* the inner edges stay white */
    VCT_CHECK(m.ring >= 96 * n);           /* the outline still blends with the clear plane */
    vc_aa_inner = 0; /* the old rule shows the mesh (187, 567 and 621 pixels): the test sees it */
    MeshCount o = aa_mesh(n, mesh_cfg[i][1], 0, NULL, NULL);
    VCT_CHECK(o.holes > 0);
    VCT_CHECK(o.ring >= 96 * n);
  }
  vc_aa_inner = was;
}
/* the mesh with depth steps of one vertex z LSB: a white edge pixel with the red triangle 1 step behind it blends with it (pink),
 * at least half of the 96 DS rows the top and bottom inner edges cross; nothing shows the backdrop; and the old rule's picture
 * differs only at its own holes (pixels with nothing behind): every pixel with a neighbour behind is drawn as before */
VCT_TEST(p21_aa_step_mesh) {
  int was = vc_aa_inner;
  static uint8_t a[MESH_MAX], b[MESH_MAX];
  for (int i = 0; i < 3; i++) {
    int n = mesh_cfg[i][0], w = 256 * n, other = 0;
    vc_aa_inner = 1;
    MeshCount m = aa_mesh(n, mesh_cfg[i][1], 1, i == 0 ? "p21_aa_step_mesh" : NULL, a);
    VCT_EQ(m.holes, 0);
    VCT_CHECK(m.pink >= 48 * n);
    VCT_CHECK(m.ring >= 96 * n);
    vc_aa_inner = 0;
    MeshCount o = aa_mesh(n, mesh_cfg[i][1], 1, NULL, b);
    for (int y = 0; y < 192 * n; y++)
      for (int x = 0; x < w; x++)
        other += px(a, w, x, y) != px(b, w, x, y) && !(mesh_d(x, y, n) >= 2 && (px(b, w, x, y) & 0xFF) != 0xFF);
    VCT_EQ(other, 0);
    VCT_CHECK(o.pink >= m.pink - o.holes);
  }
  vc_aa_inner = was;
}

/* an edge-marked pixel with nothing behind it: a white quad of polygon ID 1 over the left screen border (x -1.5..-0.5, DS x
 * 0..63, y 48..143), edge marking on (EDGE_COLOR[0] red), the rear plane's ID 0. The border column is marked against the rear
 * plane's ID (outside the screen) but no in-grid neighbour lies behind it: it keeps alpha 16 (GBATEK 51: antialiasing makes
 * edge-marked edges translucent) under either rule, red at about half over the black backdrop, not opaque */
static int border_marked(int scale, int aa, const char *emit, u32 *first) {
  VCoreState *s = frame3d(scale);
  vct_io16(s, VC_REG_DISP3DCNT, (1 << 4) | (1 << 5)); /* antialiasing and edge marking */
  vct_io16(s, VC_REG_EDGE_COLOR, 0x001F);
  vct_eng16(s, VC_ENG_A, VC_REG_BLDCNT, 0x2041);
  vcore_set_aa(s, aa);
  begin_poly(s, 0x011F00C0, 1); /* a quad, polygon ID 1 */
  v16(s, -3 * ONE / 2, -ONE / 2, 0);
  v16(s, -ONE / 2, -ONE / 2, 0);
  v16(s, -ONE / 2, ONE / 2, 0);
  v16(s, -3 * ONE / 2, ONE / 2, 0);
  end_frame(s);
  if (emit != NULL) vct_emit(s, emit);
  vcore_render(s);
  int w = 256, h = 384, n = 0;
  static uint8_t ds[256 * 384 * 4];
  const uint8_t *pic = ds;
  if (scale == 1 && aa == 1) vcore_frame_rgba(s, ds);
  else pic = vcore_picture(s, &w, &h);
  if (pic == NULL) return -1;
  *first = px(pic, w, 0, 96 * scale);
  for (int y = 50 * scale; y < 142 * scale; y++) {
    u32 c = px(pic, w, 0, y), r = c & 0xFF;
    n += c == *first && r > 0 && r < 0xFF && (c >> 8) == 0;
  }
  return n;
}
VCT_TEST(p21_aa_border_mark) {
  int was = vc_aa_inner;
  for (int i = 0; i < 3; i++) {
    int n = mesh_cfg[i][0];
    u32 c1 = 0, c0 = 0;
    vc_aa_inner = 1;
    VCT_EQ(border_marked(n, mesh_cfg[i][1], i == 0 ? "p21_aa_border_mark" : NULL, &c1), 92 * n); /* every row the same red */
    vc_aa_inner = 0;
    VCT_EQ(border_marked(n, mesh_cfg[i][1], NULL, &c0), 92 * n);
    VCT_EQ(c0, c1);
  }
  vc_aa_inner = was;
}

/* widescreen's hole fill (docs/widescreen.md, vcore_set_wide_fill) at e = 32, 1x: the picture is 320 wide, the DS's 256 at x
 * 32..287. A Gouraud quad (red to blue) on layer x 16..303 (DS x -16..271), rows 48..143, stops inside both strips; the holes
 * past it show the clear colour, under a translucent haze over the whole width (haze 0: none), which shows it still. The run
 * the holes mirror is [17, 303): the quad's last DS pixel on each side goes into the hole too. */
static const uint8_t *wide_pic(int fill, u32 clear, int e, int haze, int polys, int n) { /* polys 2-4: see below */
  VCoreState *s = frame3d(n);
  if (polys == 4) vcore_set_aa(s, 2); /* 4 samples a pixel */
  vct_io16(s, VC_REG_DISP3DCNT, 0x0008); /* alpha blending */
  vct_io32(s, VC_REG_CLEAR_COLOR, clear);
  vcore_set_wide(s, e);
  vcore_set_wide_fill(s, fill);
  if (polys) {
    gx(s, VC_OP_POLYGON_ATTR, 0x001F00C0, 0, 0);
    gx(s, VC_OP_BEGIN_VTXS, 1, 0, 0);
    gx(s, VC_OP_COLOR, 0x001F, 0, 0);
    v16(s, -0x1200, ONE / 2, 0);
    v16(s, -0x1200, -ONE / 2, 0);
    gx(s, VC_OP_COLOR, 0x7C00, 0, 0);
    const int xr = polys == 4 ? 4584 : 0x1200; /* 4: the right edge at DS x 271.25, inside a pixel */
    v16(s, xr, -ONE / 2, 0);
    v16(s, xr, ONE / 2, 0);
    gx(s, VC_OP_END_VTXS, 0, 0, 0);
  }
  if (polys == 2 || polys == 3) { /* a green post on layer x 0..7, the quad's rows: a gap of 8 columns before the quad (3: an
                                   * island on x 4..7, a particle in the hole) */
    const int x0 = polys == 2 ? -0x1400 : -0x1380;
    gx(s, VC_OP_BEGIN_VTXS, 1, 0, 0);
    gx(s, VC_OP_COLOR, 0x03E0, 0, 0);
    v16(s, x0, ONE / 2, 0);
    v16(s, x0, -ONE / 2, 0);
    v16(s, -0x1300, -ONE / 2, 0);
    v16(s, -0x1300, ONE / 2, 0);
    gx(s, VC_OP_END_VTXS, 0, 0, 0);
  }
  if (polys && haze) {
    begin_poly(s, 0x011000C0, 1); /* alpha 16, polygon ID 1, nearer than the quad */
    v16(s, -0x1400, ONE / 2, -ONE / 2);
    v16(s, -0x1400, -ONE / 2, -ONE / 2);
    v16(s, 0x1400, -ONE / 2, -ONE / 2);
    v16(s, 0x1400, ONE / 2, -ONE / 2);
  }
  end_frame(s);
  vcore_render(s);
  int w = 0, h = 0;
  const uint8_t *pic = vcore_picture(s, &w, &h);
  return w == (256 + 2 * e) * n && h == 384 * n ? pic : NULL;
}

VCT_TEST(p21_wide_fill) {
  const u32 clr = 0x001F4010; /* opaque purple */
  const int W = 320, y = 60, yc = 20;
  const uint8_t *m = wide_pic(1, clr, 32, 1, 1, 1), *k = wide_pic(2, clr, 32, 1, 1, 1), *o = wide_pic(0, clr, 32, 1, 1, 1);
  VCT_CHECK(m != NULL && k != NULL && o != NULL);
  if (vct_failed()) return;
  /* as drawn: the holes show the haze over the clear colour, not the quad */
  VCT_CHECK(px(o, W, 0, y) != px(o, W, 33, y));
  VCT_CHECK(px(o, W, 17, y) != px(o, W, 300, y)); /* (the quad's gradient: the mirror's direction shows) */
  /* mirrored about the run's ends: x 16 -> 17, 0 -> 33, 303 -> 302, 319 -> 286 (black: black); the run as drawn */
  int hole = 1;
  for (int x = 0; x < 17; x++) hole &= px(m, W, x, y) == px(o, W, 33 - x, y) && px(k, W, x, y) == 0;
  for (int x = 303; x < W; x++) hole &= px(m, W, x, y) == px(o, W, 605 - x, y) && px(k, W, x, y) == 0;
  VCT_CHECK(hole);
  VCT_EQ(px(m, W, 17, y), px(o, W, 17, y));
  VCT_EQ(px(k, W, 302, y), px(o, W, 302, y));
  /* a row whose DS edge column shows the clear colour (a sky) keeps its sides */
  VCT_EQ(px(m, W, 0, yc), px(o, W, 0, yc));
  VCT_EQ(px(k, W, 319, yc), px(o, W, 319, yc));
  /* the DS's 256 columns, and the bottom screen, are the same in every mode */
  int same = 1;
  for (int r = 0; r < 384; r++) {
    size_t at = ((size_t)r * W + (r < 192 ? 32 : 0)) * 4, n = (size_t)(r < 192 ? 256 : W) * 4;
    same &= !memcmp(m + at, o + at, n) && !memcmp(k + at, o + at, n);
  }
  VCT_CHECK(same);
  /* a transparent clear colour (alpha 0): the 2D shows past the quad (the backdrop, black), as in the DS's 256 */
  const uint8_t *t = wide_pic(1, clr & 0xFFFF, 32, 0, 1, 1);
  VCT_EQ(px(t, W, 0, y), 0u);
  VCT_CHECK(px(t, W, 33, y) != 0u);
}

/* a gap between polygons is not a hole: with a post at the left strip's outer end, the left strip stays as drawn (the gap
 * shows the haze over the clear colour), the right one is still filled */
VCT_TEST(p21_wide_fill_gap) {
  const u32 clr = 0x001F4010;
  const int W = 320, y = 60;
  const uint8_t *m = wide_pic(1, clr, 32, 1, 2, 1), *o = wide_pic(0, clr, 32, 1, 2, 1);
  VCT_CHECK(m != NULL && o != NULL);
  if (vct_failed()) return;
  VCT_CHECK(px(o, W, 3, y) != px(o, W, 12, y) && px(o, W, 12, y) != px(o, W, 20, y)); /* post, gap, quad */
  int left = 1, right = 1;
  for (int x = 0; x < 32; x++) left &= px(m, W, x, y) == px(o, W, x, y);
  for (int x = 303; x < W; x++) right &= px(m, W, x, y) == px(o, W, 605 - x, y);
  VCT_CHECK(left);
  VCT_CHECK(right);
}

/* a short run in the hole (a particle: an island of 4 columns, then 8 of gap, before the quad) is too short to hold its own
 * mirror: the hole goes on past it to the quad, which it mirrors over it (the left strip as without the island) */
VCT_TEST(p21_wide_fill_island) {
  const u32 clr = 0x001F4010;
  const int W = 320, y = 60;
  const uint8_t *m = wide_pic(1, clr, 32, 1, 3, 1), *o = wide_pic(0, clr, 32, 1, 3, 1), *p = wide_pic(1, clr, 32, 1, 1, 1);
  VCT_CHECK(m != NULL && o != NULL && p != NULL);
  if (vct_failed()) return;
  VCT_CHECK(px(o, W, 5, y) != px(o, W, 12, y) && px(o, W, 5, y) != px(p, W, 5, y)); /* (as drawn: the island shows) */
  int left = 1;
  for (int x = 0; x < 32; x++) left &= px(m, W, x, y) == px(p, W, x, y);
  VCT_CHECK(left);
}

/* edges that cut pixels, at 2x with 4 samples a pixel: the quad's right edge at DS x 271.25 is picture x 606.5, so pixel 606
 * has its left samples only. A pixel with any solid sample is solid: the hole (black) is 605 on (606 and the column before it,
 * n = 2: the edge's DS pixel), not 604 on */
VCT_TEST(p21_wide_fill_cut) {
  const u32 clr = 0x001F4010;
  const int W = 640, y = 120;
  const uint8_t *k = wide_pic(2, clr, 32, 1, 4, 2), *o = wide_pic(0, clr, 32, 1, 4, 2);
  VCT_CHECK(k != NULL && o != NULL);
  if (vct_failed()) return;
  VCT_EQ(px(k, W, 605, y), 0u);
  VCT_EQ(px(k, W, 604, y), px(o, W, 604, y));
  VCT_CHECK(px(o, W, 604, y) != 0u);
}

/* no 3D drawn, or widescreen off (at 2x: 1x without widescreen is the DS's own picture): the fill changes nothing */
VCT_TEST(p21_wide_fill_none) {
  const u32 clr = 0x001F4010;
  const uint8_t *m = wide_pic(1, clr, 32, 1, 0, 1), *k = wide_pic(2, clr, 32, 1, 0, 1), *o = wide_pic(0, clr, 32, 1, 0, 1);
  VCT_CHECK(m != NULL && k != NULL && o != NULL && !memcmp(m, o, (size_t)320 * 384 * 4) && !memcmp(k, o, (size_t)320 * 384 * 4));
  m = wide_pic(1, clr, 0, 1, 1, 2), o = wide_pic(0, clr, 0, 1, 1, 2);
  VCT_CHECK(m != NULL && o != NULL && !memcmp(m, o, (size_t)512 * 768 * 4));
}
