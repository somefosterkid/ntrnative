/* port/gpu G10's test: the fast renderer with 4 samples (shaders/g10_fast4.vert/.frag) against the exact one on hand-made
 * polygons at 3x (docs/gpu-hwraster.md). Each scene is drawn by both and their 3D layers compared pixel by pixel, a pixel's alpha
 * the mean of its four samples' (an opaque polygon over the transparent clear: 31 x covered / 4). A hole: a pixel where Fast leaves
 * out half or more of the samples Exact covers, with a 4-neighbour that loses samples too (a line or dash, as a player sees it; a
 * lone one is an X-major edge's staircase stepping one sample over: Exact's runs end at the DS's whole steps, Fast's grown line in
 * between, e.g. 22 single pixels along the rising top edge of "rise", with either rule); a dropped pixel counts as a drop.
 * Extras (Fast covers more) are counted, not failed: Fast's X-major bottom edges keep a sample row the DS's run leaves out (about
 * one a pixel along them).
 *   shade   a textured rectangle at half-pixel corners whose texture wraps to alpha-0 texels left of and above it: the pixels along
 *           its top and left edges cover samples 2 and 3 (or 1 and 3) only; shaded at sample 0, outside, their texture coordinates
 *           landed on the alpha-0 texels and the pixel was not drawn (Whitney's gym ceiling, dashed black lines, 2026-11-28)
 *   slope   a parallelogram whose top and bottom edges are X-major and slope down to the right: the DS takes the top edge's whole
 *           run (its samples above the line), which Fast grows to; the top-left test of A's sign alone took the top edge for a
 *           bottom one (and grew the bottom edge instead): the top edge's samples left out (the Nimbasa coaster's rails)
 *   rise    the same sloping up to the right: both rules agree (the control)
 *   both    slope, textured with t = 0 along its top edge (the texture wraps to alpha-0 texels above it): a pixel whose only
 *           samples are grown ones shades just inside the edge, as AA off's grown pixel
 *   turn    both from its bottom-left corner (the top edge is polygon edge 1: vF bit 15, the vertex shader's j == 1)
 *   corner  parallelograms whose top-left corner is neither the leftmost nor the topmost vertex, at fractions of a pixel apart
 *   pent    a diamond cut by the screen's left edge (a pentagon: fan triangles 1 to 3, the middle one's edges 0 and 2 inner)
 *   persp   a parallelogram in 3D (w 1.2 to 2.4: the attributes at the moved shading point perspective-correct); its flat X-major top
 *           edge's samples up to a row above the line, which the DS's run takes (the run ends where the line crosses the next row,
 *           rounded): 7/8 of a row left one out at every run's end (24 holes, BWPORT_FAST4_FIX bit 2 off)
 *   tie     two parallelograms whose X-major top edges fall 256 rows over 384 columns of the 2N grid (dy a power of two: the DS's
 *           slope exact), one down to the right from its top-left corner (its rows' right ends), one down to the left (left ends): on
 *           every other row the run's end lies exactly half way (2 (k + 1) |dx| / dy odd), which the DS's run, rounded half up,
 *           takes. g10_fast.c's top-left offset of a right edge (e[2] -= 1/1024) left that sample out (128 of them), and float
 *           rounding decided a left end's (until 2026-11-28)
 *   inner   persp with its texture over 3 tiles (0 to 24): alpha-0 texels inside the polygon and t = 24 along its bottom edge. The
 *           older drop class, guarded at its count rather than 0: there an alpha-0 texel's boundary turns any difference in the
 *           attributes into a row of dropped pixels (Fast's fan of planes against the DS's edge walk, here perspective; and the DS
 *           taking an X-major edge's attributes on the edge, t = 24 exactly: texel row 0, where Fast's point just inside takes row 7)
 *   line    lines (quads with two vertices on each end); dot: dots on texels of each colour
 * The other textures put their alpha-0 texels outside the polygons only (beyond the top and left edges), which keeps inner's class
 * out of them (and also t on its 1/16 grid not planar on a quad, or a clipped vertex's rounded position, as pent's first form had).
 * A plain main: build/gpu/gpu_t10 [--png DIR] (DIR/NAME_exact.png, NAME_fast.png). Exit 0 pass, 1 fail, 77 skip (this core has no
 * fast renderer, or no headless context). BWPORT_FAST4_FIX=0 draws the rules before 2026-11-28 (the test then fails; 6, 5 and 3 each
 * turn one rule off and fail too). */
#include "gpu.h"
#include "vc_shared.h"
#include "vcore.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { N = 3 };

static void io16(VCoreState *s, u32 ofs, u16 v) { s->io9[ofs] = (u8)v, s->io9[ofs + 1] = (u8)(v >> 8); }
static void io32(VCoreState *s, u32 ofs, u32 v) { io16(s, ofs, (u16)v), io16(s, ofs + 2, (u16)(v >> 16)); }
static void gx(VCoreState *s, u32 op, u32 n, const u32 *p) {
  s->gx = (u32 *)realloc(s->gx, sizeof(u32) * (s->gx_words + 1 + n));
  s->gx[s->gx_words++] = op | n << 8;
  for (u32 i = 0; i < n; i++) s->gx[s->gx_words++] = p[i];
}
static void gx1(VCoreState *s, u32 op, u32 v) { gx(s, op, 1, &v); }

/* a vertex at DS pixel (x2 / 2, y2 / 2) (identity matrices, the whole viewport: x = x2 / 256 - 1, y = 1 - y2 / 192 in 1.12; y2 a
 * multiple of 3 for an exact value), texture coordinates s, t in texels */
static void vtx(VCoreState *s, int x2, int y2, int ts, int tt) {
  gx1(s, VC_OP_TEXCOORD, (u32)(ts * 16 & 0xFFFF) | (u32)(tt * 16 & 0xFFFF) << 16);
  u32 p[2] = {((u32)(x2 * 16 - 4096) & 0xFFFF) | ((u32)(4096 - y2 * 4096 / 192) & 0xFFFF) << 16, 0};
  gx(s, VC_OP_VTX_16, 2, p);
}
/* a vertex at DS pixel (x, y) with clip w (persp's projection: w = z + 1; 1 with the identity), s, t in texels (to 1/16) */
static void vtxf(VCoreState *s, double x, double y, double w, double ts, double tt) {
  gx1(s, VC_OP_TEXCOORD, (u32)((int)(ts * 16) & 0xFFFF) | (u32)((int)(tt * 16) & 0xFFFF) << 16);
  int X = (int)((x / 128 - 1) * w * 4096), Y = (int)((1 - y / 96) * w * 4096), Z = (int)((w - 1) * 4096);
  u32 p[2] = {((u32)X & 0xFFFF) | ((u32)Y & 0xFFFF) << 16, (u32)Z & 0xFFFF};
  gx(s, VC_OP_VTX_16, 2, p);
}

/* a vertex at (x, y, z) (1.0 = 4096), s, t in texels (to 1/16) */
static void vtx3(VCoreState *s, double x, double y, double z, double ts, double tt) {
  gx1(s, VC_OP_TEXCOORD, (u32)((int)(ts * 16) & 0xFFFF) | (u32)((int)(tt * 16) & 0xFFFF) << 16);
  u32 p[2] = {((u32)(int)(x * 4096) & 0xFFFF) | ((u32)(int)(y * 4096) & 0xFFFF) << 16, (u32)(int)(z * 4096) & 0xFFFF};
  gx(s, VC_OP_VTX_16, 2, p);
}

/* a vertex at (x, y) on the 2N grid (6x: N = 3, 4 samples), s, t in texels: the 1.12 values that gpu_vertex_pos and vcore's
 * vertex_pos (floor((X + 4096) N / 16), floor((4096 - Y) 3 N / 64)) place exactly there */
static void vtxg(VCoreState *s, int x, int y, int ts, int tt) {
  gx1(s, VC_OP_TEXCOORD, (u32)(ts * 16 & 0xFFFF) | (u32)(tt * 16 & 0xFFFF) << 16);
  int X = (16 * x + N - 1) / N - 4096, Y = 4096 - (64 * y + 3 * N - 1) / (3 * N);
  u32 p[2] = {((u32)X & 0xFFFF) | ((u32)Y & 0xFFFF) << 16, 0};
  gx(s, VC_OP_VTX_16, 2, p);
}

/* a frame with the 3D layer on BG0, the clear transparent; tex: an 8 x 8 4-colour texture repeated in s and t, its row 7 and column
 * 7 colour 0 (transparent), the rest colour 1 + (x + y) % 3 (red, green, blue: one texel over is another colour, for the colour
 * check), else no texture (white); persp: the projection w = z + 1 (vtxf's w) */
static VCoreState *scene(int tex, int persp) {
  VCoreState *s = vcore_create();
  if (s == NULL) exit(1);
  io32(s, VC_REG_DISPCNT, 0x00010108);
  io16(s, VC_REG_DISP3DCNT, tex ? 1 : 0);
  io32(s, VC_REG_CLEAR_COLOR, 0);
  io32(s, VC_REG_CLEAR_DEPTH, 0x7FFF);
  s->io9[VC_REG_VRAMCNT_A] = 0x83; /* texture image slot 0 */
  s->io9[VC_REG_VRAMCNT_A + 4] = 0x83; /* E: the texture palette */
  u8 *t = s->vram, *pl = s->vram + vc_bank_offset[4];
  for (int y = 0; y < 8; y++)
    for (int x = 0; x < 8; x++)
      if (x != 7 && y != 7) t[y * 2 + x / 4] |= (u8)((1 + (x + y) % 3) << (x % 4 * 2));
  pl[2] = 0x1F, pl[4] = 0xE0, pl[5] = 0x03, pl[7] = 0x7C; /* colours 1, 2, 3: red, green, blue */
  gx1(s, VC_OP_MTX_MODE, 0), gx(s, VC_OP_MTX_IDENTITY, 0, NULL);
  if (persp) { /* the DS's row vector times the matrix: w = z m[11] + m[15] */
    u32 m[16] = {0};
    m[0] = m[5] = m[10] = m[11] = m[15] = 4096;
    gx(s, VC_OP_MTX_LOAD_4x4, 16, m);
  }
  gx1(s, VC_OP_MTX_MODE, 2), gx(s, VC_OP_MTX_IDENTITY, 0, NULL);
  gx1(s, VC_OP_VIEWPORT, 0xBFFF0000u);
  gx1(s, VC_OP_POLYGON_ATTR, 0x001F00C0u); /* both faces, alpha 31 */
  gx1(s, VC_OP_TEXIMAGE_PARAM, tex ? 1u << 16 | 1u << 17 | 2u << 26 | 1u << 29 : 0);
  gx1(s, VC_OP_PLTT_BASE, 0);
  gx1(s, VC_OP_COLOR, 0x7FFF);
  return s;
}
static void scene_end(VCoreState *s) {
  gx(s, VC_OP_END_VTXS, 0, NULL);
  gx1(s, VC_OP_SWAP_BUFFERS, 0);
}

/* a parallelogram from corner (x, y) along (ux, uy) and (vx, vy), s from 0 to su along u, t from 0 to tv along v, its vertices from
 * corner r on (0: the corner first; 1: the one before it first, so that its two edges are polygon edges 0 and 1) */
static void para(VCoreState *s, double x, double y, double ux, double uy, double vx, double vy, double su, double tv, int r, double w) {
  double px[4] = {x, x + ux, x + ux + vx, x + vx}, py[4] = {y, y + uy, y + uy + vy, y + vy};
  double ps[4] = {0, su, su, 0}, pt[4] = {0, 0, tv, tv};
  for (int i = 0; i < 4; i++) {
    int j = (i + 4 - r) % 4;
    vtxf(s, px[j], py[j], w, ps[j], pt[j]);
  }
}

static int cov(uint32_t px) { return (VC_A5(px) * 4 + 15) / 31; } /* the samples covered (alpha 0, 8, 16, 23, 31) */

static int render(GpuCore *g, GpuOptions *o, int fast, VCoreState *s, uint32_t *out) {
  o->fast = fast;
  gpu_set_options(g, o);
  if (gpu_render_3d(g, s) != 0) return -1;
  gpu_read_3d(g, out, NULL);
  return 0;
}

static void png(const char *dir, const char *name, const char *side, const uint32_t *px, int w, int h) {
  if (dir == NULL) return;
  uint8_t *rgba = malloc((size_t)w * h * 4);
  if (rgba == NULL) return;
  for (int i = 0; i < w * h; i++) {
    uint32_t c = px[i];
    int a = VC_A5(c);
    rgba[i * 4 + 0] = (uint8_t)(VC_R6(c) * a * 255 / (63 * 31));
    rgba[i * 4 + 1] = (uint8_t)(VC_G6(c) * a * 255 / (63 * 31));
    rgba[i * 4 + 2] = (uint8_t)(VC_B6(c) * a * 255 / (63 * 31));
    rgba[i * 4 + 3] = 255;
  }
  char path[1024];
  snprintf(path, sizeof path, "%s/%s_%s.png", dir, name, side);
  vcore_write_png(path, rgba, w, h);
  free(rgba);
}

/* the scenes (see the top) and each one's limits (today's counts and a margin: TODAY below, gpu_t10 with Metal on the Mac,
 * 2026-11-28): pixels Exact draws that Fast drops (an alpha-0 texel at its shading point), pixels where Fast leaves out any of
 * Exact's samples, of them those where it leaves out 2 or more, pixels with samples only Fast covers, pixels both draw (2 or more
 * samples) whose colours differ by 8 or more of 63. A single sample left out is an edge's whole class here: one row at a run's end
 * (BWPORT_FAST4_FIX=3, a 7/8 row: slope 46, both 46, turn 46) never puts two in one pixel, so it is limited too: 4 where today has
 * none (another GPU's float rounding). Corner's and persp's single samples: Y-major left edges whose floored x the DS takes more
 * than 63/64 of a pixel left (dy over 64 pixels). persp's drop: the fan's first vertex, whose
 * two edges no triangle has both of (a grown sample there moved inside one of them only). A line's holes are not counted: Exact
 * draws the DS's staircase of DS pixels, Fast a thin line */
enum { SHADE, SLOPE, RISE, BOTH, TURN, CORNER, PENT, PERSP, TIE, INNER, LINE, DOT, NSCENE };
static const struct { const char *name; int tex, persp, drops, less, lost2, more, colour; } scenes[NSCENE] = {
  /*                     tex persp drops less lost2 more colour     TODAY: drops less lost2 more colour */
  [SHADE] = {"shade",   1, 0, 0, 4, 8, 8, 13},       /*  0     0    0    0    5 */
  [SLOPE] = {"slope",   0, 0, 0, 4, 8, 538, 8},      /*  0     0    0  506    0 */
  [RISE] = {"rise",     0, 0, 0, 4, 8, 569, 8},      /*  0     0    0  536    0 */
  [BOTH] = {"both",     1, 0, 0, 4, 8, 538, 168},    /*  0     0    0  506  159 */
  [TURN] = {"turn",     1, 0, 0, 4, 8, 538, 168},    /*  0     0    0  506  159 */
  [CORNER] = {"corner", 1, 0, 0, 20, 8, 3247, 1365}, /*  0    15    0 3056 1285 */
  [PENT] = {"pent",     1, 0, 0, 4, 8, 425, 513},    /*  0     0    0  400  483 */
  [PERSP] = {"persp",   1, 1, 1, 12, 9, 466, 262},   /*  1     9    1  439  247 */
  [TIE] = {"tie",       0, 0, 0, 4, 8, 545, 8},      /*  0     0    0  512    0 */
  [INNER] = {"inner",   1, 1, 150, 160, 128, 145, 740}, /* 143 151  120  135  696 */
  [LINE] = {"line",     1, 0, 0, 1455, 1383, 1483, 29}, /* 0 1370 1302 1396   21 */
  [DOT] = {"dot",       1, 0, 0, 4, 8, 8, 8},        /*  0     0    0    0    0 */
};

static void draw(VCoreState *s, int c) {
  switch (c) {
  case SHADE: /* (40.5, 40.5) - (120.5, 100.5) */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtx(s, 81, 81, 0, 0), vtx(s, 241, 81, 6, 0), vtx(s, 241, 201, 6, 6), vtx(s, 81, 201, 0, 6);
    break;
  case RISE: /* (40, 81) - (200, 60) - (200, 129) - (40, 150) */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtx(s, 80, 162, 0, 0), vtx(s, 400, 120, 6, 0), vtx(s, 400, 258, 6, 6), vtx(s, 80, 300, 0, 6);
    break;
  case SLOPE: case BOTH: /* (40, 60) - (200, 81) - (200, 150) - (40, 129) */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtx(s, 80, 120, 0, 0), vtx(s, 400, 162, 6, 0), vtx(s, 400, 300, 6, 6), vtx(s, 80, 258, 0, 6);
    break;
  case TURN: /* both from its bottom-left corner: the top edge is polygon edge 1, the first triangle's edge 1 */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtx(s, 80, 258, 0, 6), vtx(s, 80, 120, 0, 0), vtx(s, 400, 162, 6, 0), vtx(s, 400, 300, 6, 6);
    break;
  case CORNER: /* 4 x 3 parallelograms, their top-left corner neither the leftmost nor the topmost vertex (the left edge comes up
                * to it from the left, the top edge leaves it rising), at fractions of a pixel apart; half from that corner (the fan's
                * first vertex), half from the one before it */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    for (int j = 0; j < 3; j++)
      for (int i = 0; i < 4; i++) {
        int q = j * 4 + i;
        para(s, 20 + 58 * i + q * 0.0625, 24 + 56 * j + q * 0.09375, 44, -7, -6, 34, 6, 6, q & 1, 1);
      }
    break;
  case PENT: /* a diamond cut by the screen's left edge: a pentagon (fan triangles 1 to 3, the middle one's edges 0 and 2 inner), the
              * texture one tile along its edges (0 to 6) */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtxf(s, -20, 96, 1, 0, 6), vtxf(s, 40, 40, 1, 0, 0), vtxf(s, 100, 96, 1, 6, 0), vtxf(s, 40, 150, 1, 6, 6);
    break;
  case PERSP: /* a parallelogram in 3D (w = z + 1: 1.9 at the top left, 2.4 bottom left, 1.2 top right, 1.7 bottom right), its
                * texture one tile (64 to 70: large, so that w taken at another point than the shading one shows) alpha 0 above its
                * top edge and left of its left edge as shade's */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtx3(s, -0.75, 0.55, 0.9, 64, 64), vtx3(s, 0.55, 0.3, 0.2, 70, 64), vtx3(s, 0.55, -0.5, 0.7, 70, 70), vtx3(s, -0.75, -0.25, 1.4, 64, 70);
    break;
  case TIE: /* two parallelograms, their top edges 384 x 256 on the 2N grid: (20, 20) - (84, 62.67) - (84, 142.67) - (20, 100) and
              * its mirror image right of x = 128 */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtxg(s, 120, 120, 0, 0), vtxg(s, 504, 376, 0, 0), vtxg(s, 504, 856, 0, 0), vtxg(s, 120, 600, 0, 0);
    vtxg(s, 1416, 120, 0, 0), vtxg(s, 1416, 600, 0, 0), vtxg(s, 1032, 856, 0, 0), vtxg(s, 1032, 376, 0, 0);
    break;
  case INNER: /* persp's polygon, its texture over 3 tiles */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtx3(s, -0.75, 0.55, 0.9, 0, 0), vtx3(s, 0.55, 0.3, 0.2, 24, 0), vtx3(s, 0.55, -0.5, 0.7, 24, 24), vtx3(s, -0.75, -0.25, 1.4, 0, 24);
    break;
  case LINE: /* lines (quads with two vertices on each end), Y-major, t along them from 0 to 6. Not X-major: an opaque polygon's X-major
              * line (no edge marking, no antialiasing) is not drawn on the DS (vcore p16_raster.c, measured), so not by Exact; Fast
              * draws it */
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    vtxf(s, 60.25, 60.5, 1, 3, 0), vtxf(s, 75.5, 180.25, 1, 3, 6), vtxf(s, 75.5, 180.25, 1, 3, 6), vtxf(s, 60.25, 60.5, 1, 3, 0);
    vtxf(s, 150.5, 20.25, 1, 2, 0), vtxf(s, 120.25, 150.5, 1, 2, 6), vtxf(s, 120.25, 150.5, 1, 2, 6), vtxf(s, 150.5, 20.25, 1, 2, 0);
    break;
  case DOT: /* dots (a quad's four vertices on one point) on texels of each colour; shown at any depth (attribute bit 13 and
             * DISP_1DOT_DEPTH) */
    io16(s, VC_REG_DISP_1DOT_DEPTH, 0x7FFF);
    gx1(s, VC_OP_POLYGON_ATTR, 0x001F20C0u);
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    for (int i = 0; i < 6; i++)
      for (int k = 0; k < 4; k++) vtxf(s, 30 + 30 * i + 0.25 * i, 60.5 + 0.2 * i, 1, i % 3 + 0.5, 1.5);
    break;
  }
}

int main(int argc, char **argv) {
  const char *dir = argc > 2 && !strcmp(argv[1], "--png") ? argv[2] : NULL;
  char err[1024];
#ifdef __APPLE__
  int api = GPU_API_METAL;
  GpuCtx *ctx = NULL;
#else
  int api = GPU_API_GL;
  GpuCtx *ctx = gpu_ctx_headless(api, err, sizeof err);
  if (ctx == NULL) {
    printf("SKIP gpu_t10: %s\n", err);
    return 77;
  }
#endif
  GpuCore *g = gpu_create(ctx ? gpu_ctx_getproc(ctx) : NULL, api, N, 2, err, sizeof err);
  if (g == NULL) {
    printf("SKIP gpu_t10: %s\n", err);
    return 77;
  }
  GpuOptions o;
  gpu_options_from_env(&o);
  if (!gpu_fast_supported(g)) {
    printf("SKIP gpu_t10: no fast renderer: %s\n", gpu_fast_how(g));
    return 77;
  }
  const int W = VC_W * N, H = VC_H * N;
  uint32_t *ex = malloc((size_t)W * H * 4), *fa = malloc((size_t)W * H * 4), *fu = malloc((size_t)W * H * 4);
  if (ex == NULL || fa == NULL || fu == NULL) return 1;
  int fails = 0;
  for (int c = 0; c < NSCENE; c++) {
    VCoreState *s = scene(scenes[c].tex, scenes[c].persp);
    draw(s, c);
    scene_end(s);
    vcore_render(s);
    if (render(g, &o, 0, s, ex) != 0 || render(g, &o, 1, s, fa) != 0) {
      printf("FAIL %s: a render failed\n", scenes[c].name);
      return 1;
    }
    /* Fast untextured: a pixel it covers so but not textured, which Exact draws, was dropped by an alpha-0 texel at its shading point */
    io16(s, VC_REG_DISP3DCNT, 0);
    if (render(g, &o, 1, s, fu) != 0) return 1;
    long holes = 0, less = 0, lost2 = 0, more = 0, colour = 0, drawn = 0, drops = 0;
#define LOST(i) (cov(ex[i]) - cov(fa[i]) > 0 ? cov(ex[i]) - cov(fa[i]) : 0)
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        int i = y * W + x, l = LOST(i);
        drawn += VC_A5(ex[i]) > 0;
        int dr = scenes[c].tex && cov(ex[i]) > 0 && cov(fa[i]) == 0 && cov(fu[i]) > 0;
        drops += dr;
        less += l > 0, lost2 += l >= 2, more += cov(fa[i]) > cov(ex[i]);
        if (l >= 2 && !dr && ((x > 0 && LOST(i - 1)) || (x + 1 < W && LOST(i + 1)) || (y > 0 && LOST(i - W)) || (y + 1 < H && LOST(i + W))))
          holes++;
        if (cov(ex[i]) >= 2 && cov(fa[i]) >= 2) {
          int d = abs((int)VC_R6(ex[i]) - (int)VC_R6(fa[i])), dg = abs((int)VC_G6(ex[i]) - (int)VC_G6(fa[i]));
          int db = abs((int)VC_B6(ex[i]) - (int)VC_B6(fa[i]));
          colour += d >= 8 || dg >= 8 || db >= 8;
        }
      }
#undef LOST
    int ok = (holes == 0 || c == LINE) && drops <= scenes[c].drops && drawn > 0 && less <= scenes[c].less && lost2 <= scenes[c].lost2 &&
             more <= scenes[c].more && colour <= scenes[c].colour;
    printf("%s %s: %ld pixels drawn, %ld holes, %ld dropped (at most %d); pixels Fast leaves samples out of %ld (at most %d; 2 or more %ld, "
           "at most %d), with samples only Fast covers %ld (at most %d), in another colour %ld (at most %d)\n",
           ok ? "ok  " : "FAIL", scenes[c].name, drawn, holes, drops, scenes[c].drops, less, scenes[c].less, lost2, scenes[c].lost2, more,
           scenes[c].more, colour, scenes[c].colour);
    fails += !ok;
    png(dir, scenes[c].name, "exact", ex, W, H);
    png(dir, scenes[c].name, "fast", fa, W, H);
    vcore_destroy(s);
  }
  gpu_destroy(g);
  return fails ? 1 : 0;
}
