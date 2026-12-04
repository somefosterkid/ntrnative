/* port/gpu: widescreen's hole fill (docs/widescreen.md), pass F (shaders/g06_fill.frag) and pass C's side strips
 * (g07_compose.frag c_3d_side), against vcore's (p21_scale.c fill_side) on hand-made frames at e = 32: vcore's p21_wide_fill
 * scene, a Gouraud quad that stops inside both side strips under a translucent haze over the whole width (which shows the clear
 * colour still), at 1x and 2x, with 1 and 4 samples, with the fill mirrored, black and off, and its variants (kinds):
 *   post     a post at the left strip's outer end, wider than the hole past it: a gap, not a hole (the left strip stays as drawn)
 *   island   a short opaque quad in the left hole (a particle): mirrored over, the strip as without it (fill_hole's run rule)
 *   cut      edges that cut pixels: the right edge at DS x 271.25 (at 2x with 4 samples only its left samples are solid: the
 *            "any sample" rule, sample 1's bit 30), the left at DS x -0.5 (the hole ends at the DS's edge, never past it)
 *   hofs     BG0HOFS 5 (the sides take the unscrolled layer)
 *   bg       a text BG1 over the 3D (priority 0, continued into the sides): the fill stays under it
 *   edgefog  edge marking and fog (the quad's edges at the seam: the hole takes the edge pixel)
 * Checks: the top screen's side strips are the same pixels as vcore's; mirrored and black differ from off there (the holes were
 * filled); the DS's 256 columns are the same in every mode; island's mirrored strips are plain's. Skips without a headless
 * context. */
#include "g07_compose.h"
#include "gpu.h"
#include "vc_shared.h"
#include "vcore.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { E = 32 };
enum { K_PLAIN, K_POST, K_ISLAND, K_CUT, K_HOFS, K_BG, K_EDGEFOG, K_N };
static const char *const kName[K_N] = {"plain", "post", "island", "cut", "hofs", "bg", "edgefog"};

static void io8(VCoreState *s, u32 ofs, u8 v) { s->io9[ofs] = v; }
static void io16(VCoreState *s, u32 ofs, u16 v) { s->io9[ofs] = (u8)v, s->io9[ofs + 1] = (u8)(v >> 8); }
static void io32(VCoreState *s, u32 ofs, u32 v) { io16(s, ofs, (u16)v), io16(s, ofs + 2, (u16)(v >> 16)); }
static void gx(VCoreState *s, u32 op, u32 n, const u32 *p) {
  s->gx = (u32 *)realloc(s->gx, sizeof(u32) * (s->gx_words + 1 + n));
  s->gx[s->gx_words++] = op | n << 8;
  for (u32 i = 0; i < n; i++) s->gx[s->gx_words++] = p[i];
}
static void gx1(VCoreState *s, u32 op, u32 v) { gx(s, op, 1, &v); }
static void vtx(VCoreState *s, int x, int y, int z) {
  u32 p[2] = {(u32)(x & 0xFFFF) | (u32)(y & 0xFFFF) << 16, (u32)(z & 0xFFFF)};
  gx(s, VC_OP_VTX_16, 2, p);
}

/* the frame at N = n; wide: vcore draws it wide itself, else the geometry only is wide (the GPU draws it: gpu_render's way) */
static VCoreState *scene(int n, int k, int fill, int wide, int kind) {
  VCoreState *s = vcore_create();
  if (s == NULL) exit(1);
  io32(s, VC_REG_DISPCNT, kind == K_BG ? 0x00010308 : 0x00010108); /* display mode 1, BG0 on, BG0 is the 3D (bg: and BG1) */
  io16(s, VC_REG_POWCNT1, 0x820F);      /* engine A on the top screen */
  io16(s, VC_REG_DISP3DCNT, kind == K_EDGEFOG ? 0x00A8 : 0x0008); /* alpha blending (edgefog: edge marking, fog) */
  io32(s, VC_REG_CLEAR_COLOR, 0x001F4010); /* opaque purple, polygon ID 0 */
  io32(s, VC_REG_CLEAR_DEPTH, 0x7FFF);
  if (kind == K_HOFS) io16(s, VC_REG_BG0HOFS, 5);
  if (kind == K_EDGEFOG) {
    io16(s, VC_REG_EDGE_COLOR, 0x7FE0);              /* IDs 0-7: cyan */
    io32(s, VC_REG_FOG_COLOR, 0x001F | 31u << 16);   /* red, opaque */
    io16(s, VC_REG_FOG_OFFSET, 0);
    for (int i = 0; i < 32; i++) io8(s, VC_REG_FOG_TABLE + i, 64); /* half fog at every depth */
  }
  if (kind == K_BG) { /* BG1: 4bpp text, map at 0x800, tile 1 white, on every other tile column of tile rows 10-13 */
    io16(s, VC_REG_BG0CNT, 0x0001), io16(s, VC_REG_BG1CNT, 0x0100);
    io8(s, VC_REG_VRAMCNT_A, 0x81);  /* bank A: engine A's BG VRAM */
    u8 *v = s->vram + vc_bank_offset[VC_BANK_A];
    memset(v + 32, 0x11, 32);
    for (int ty = 10; ty < 14; ty++)
      for (int tx = 0; tx < 32; tx += 2) v[0x800 + (ty * 32 + tx) * 2] = 1;
    s->pltt[2] = 0xFF, s->pltt[3] = 0x7F;
  }
  if (wide)
    vcore_set_scale(s, n), vcore_set_aa(s, k), vcore_set_wide(s, E), vcore_set_wide_sidebg(s, kind == K_BG ? 2u : 0u);
  else
    vcore_set_wide_clip(s, E);
  vcore_set_wide_fill(s, fill);
  gx1(s, VC_OP_MTX_MODE, 0), gx(s, VC_OP_MTX_IDENTITY, 0, NULL);
  gx1(s, VC_OP_MTX_MODE, 2), gx(s, VC_OP_MTX_IDENTITY, 0, NULL);
  gx1(s, VC_OP_VIEWPORT, 0xBFFF0000u);
  /* the quad: DS x -16 .. 271 (cut: -0.5 .. 271.25; DS x = 128 (1 + v / 4096)), rows 48 .. 143, red to blue (edgefog: ID 2, fog) */
  gx1(s, VC_OP_POLYGON_ATTR, kind == K_EDGEFOG ? 0x021F80C0u : 0x001F00C0u);
  const int xl = kind == K_CUT ? -4112 : -0x1200, xr = kind == K_CUT ? 4584 : 0x1200;
  gx1(s, VC_OP_BEGIN_VTXS, 1);
  gx1(s, VC_OP_COLOR, 0x001F);
  vtx(s, xl, 0x800, 0), vtx(s, xl, -0x800, 0);
  gx1(s, VC_OP_COLOR, 0x7C00);
  vtx(s, xr, -0x800, 0), vtx(s, xr, 0x800, 0);
  gx(s, VC_OP_END_VTXS, 0, NULL);
  if (kind == K_POST || kind == K_ISLAND) { /* green: post DS x -32 .. -25 (a gap of 8 columns before the quad), island -28 .. -25 */
    const int x0 = kind == K_POST ? -0x1400 : -0x1380;
    gx1(s, VC_OP_POLYGON_ATTR, 0x001F00C0u);
    gx1(s, VC_OP_BEGIN_VTXS, 1);
    gx1(s, VC_OP_COLOR, 0x03E0);
    vtx(s, x0, 0x800, 0), vtx(s, x0, -0x800, 0), vtx(s, -0x1300, -0x800, 0), vtx(s, -0x1300, 0x800, 0);
    gx(s, VC_OP_END_VTXS, 0, NULL);
  }
  gx1(s, VC_OP_POLYGON_ATTR, 0x011000C0u); /* the haze: alpha 16, polygon ID 1, nearer, the whole wide row */
  gx1(s, VC_OP_COLOR, 0x7FFF);
  gx1(s, VC_OP_BEGIN_VTXS, 1);
  vtx(s, -0x1400, 0x800, -0x800), vtx(s, -0x1400, -0x800, -0x800), vtx(s, 0x1400, -0x800, -0x800), vtx(s, 0x1400, 0x800, -0x800);
  gx(s, VC_OP_END_VTXS, 0, NULL);
  gx1(s, VC_OP_SWAP_BUFFERS, 0);
  vcore_render(s);
  return s;
}

/* pixels of the top screen that differ in columns [x0, x1) (3 bytes a pixel compared) */
static long differ(const uint8_t *a, const uint8_t *b, int W, int H, int x0, int x1) {
  long d = 0;
  for (int y = 0; y < H; y++)
    for (int x = x0; x < x1; x++) d += memcmp(a + ((size_t)y * W + x) * 4, b + ((size_t)y * W + x) * 4, 3) != 0;
  return d;
}

int main(void) {
  char err[1024];
#ifdef __APPLE__
  int api = GPU_API_METAL;
  GpuCtx *ctx = NULL;
#else
  int api = GPU_API_GL;
  GpuCtx *ctx = gpu_ctx_headless(api, err, sizeof err);
  if (ctx == NULL) {
    printf("SKIP gpu_t07: %s\n", err);
    return 77;
  }
#endif
  int fails = 0;
  for (int t = 0; t < 4; t++) {
    const int n = 1 + (t & 1), k = 1 + (t >> 1); /* N, k x k samples */
    GpuCore *g = gpu_create_wide(ctx ? gpu_ctx_getproc(ctx) : NULL, api, n, k, E, err, sizeof err);
    G07 *c = g == NULL ? NULL : api == GPU_API_METAL ? g07_create_metal_wide(n, E, err, sizeof err) : g07_create_wide(n, E, err, sizeof err);
    if (g == NULL || c == NULL) {
      printf("SKIP gpu_t07: %s\n", err);
      return 77;
    }
    const int W = (VC_W + 2 * E) * n, H = VC_H * n, pe = E * n;
    uint8_t *plain = NULL; /* plain's mirrored frame (island's must match it in the sides) */
    for (int kind = 0; kind < K_N; kind++) {
      uint8_t *fr[3];
      long side[3], filled[3] = {0, 0, 0}, ds[3] = {0, 0, 0};
      for (int fill = 0; fill < 3; fill++) {
        VCoreState *v = scene(n, k, fill, 1, kind), *s = scene(n, k, fill, 0, kind);
        int w = 0, h = 0;
        const uint8_t *pic = vcore_picture(v, &w, &h);
        fr[fill] = malloc((size_t)W * H * 2 * 4);
        if (fr[fill] == NULL || pic == NULL || w != W || gpu_render_3d(g, s) != 0) {
          printf("FAIL gpu_t07: %s N %d k %d fill %d: a render failed\n", kName[kind], n, k, fill);
          return 1;
        }
        g07_set_fill(c, gpu_fill_tex(g));
        g07_set_sidebg(c, kind == K_BG ? 2u : 0u);
        if (g07_compose(c, s, NULL, gpu_3d_tex(g), n, 0) != 0) {
          printf("FAIL gpu_t07: %s N %d k %d fill %d: compose failed\n", kName[kind], n, k, fill);
          return 1;
        }
        g07_read_frame(c, fr[fill]);
        side[fill] = differ(pic, fr[fill], W, H, 0, pe) + differ(pic, fr[fill], W, H, W - pe, W);
        if (fill > 0) {
          filled[fill] = differ(fr[0], fr[fill], W, H, 0, pe) + differ(fr[0], fr[fill], W, H, W - pe, W);
          ds[fill] = differ(fr[0], fr[fill], W, H, pe, W - pe);
        }
        vcore_destroy(v), vcore_destroy(s);
      }
      long isl = kind == K_ISLAND && plain != NULL ? differ(plain, fr[1], W, H, 0, pe) + differ(plain, fr[1], W, H, W - pe, W) : 0;
      int bad = side[0] || side[1] || side[2] || !filled[1] || !filled[2] || ds[1] || ds[2] || isl;
      printf("%s %-7s N %d k %d: side pixels unlike vcore's %ld / %ld / %ld (off / mirror / black), filled %ld / %ld, the DS's 256 "
             "changed %ld / %ld%s\n", bad ? "FAIL" : "ok", kName[kind], n, k, side[0], side[1], side[2], filled[1], filled[2], ds[1],
             ds[2], kind == K_ISLAND ? (isl ? ", the island shows" : ", the island mirrored over") : "");
      fails += bad;
      if (kind == K_PLAIN) plain = fr[1], fr[1] = NULL;
      for (int fill = 0; fill < 3; fill++) free(fr[fill]);
    }
    free(plain);
    g07_destroy(c);
    gpu_destroy(g);
  }
  printf("gpu_t07: %s\n", fails ? "FAIL" : "ok");
  return fails ? 1 : 0;
}
