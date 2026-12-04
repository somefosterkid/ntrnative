// port/gpu pass F: widescreen's hole fill, the bounds (docs/widescreen.md; vcore p21_scale.c fill_hole / fill_bounds, the same
// rule). One fragment per row of the 3D layer (a 1 x 192 N target, R32UI): the run of the row's pixels that the side strips'
// holes mirror, a | b << 16 (pass C's c_3d_side fills columns below a and from b on). A pixel is solid when an opaque polygon was
// written there (pass R's F_SOLID; k = 2: sample 1's bit 30 of .x, set when any of the four samples is). Each side's hole, from
// its strip's outer end (f_hole): none when the DS's edge column is not solid (the clear colour shown on purpose: a sky); else up
// to the outermost solid run of the strip that holds its own mirror image (so the hole mirrors solid pixels only; a shorter run
// nearer the outer end, an opaque particle drifting through the hole, is part of it and is mirrored over), plus the run's first
// DS pixel (a polygon's edge: edge marking, antialiasing), never past the DS's edge; a gap between the run and the DS stays as
// drawn. No run holds its mirror (a crack in the DS's 256 cuts them short): up to the outermost solid pixel.
// In: pass R's samples (uSamp). Only for a wide 3D layer with the fill on; the width and N come from uSamp's size.
layout(location = 0) out uint oFill;

bool f_solid(int x, int y) {
#if G_K == 2
  return (texelFetch(uSamp, ivec3(x, y, 1), 0).x & (1u << 30)) != 0u;
#else
  return ((texelFetch(uSamp, ivec3(x, y, 0), 0).y >> 16) & F_SOLID) != 0u;
#endif
}

// one side's hole in row y: its width from the strip's outer end (0 none); side 1 counts the columns from the right (W - 1 - i).
// pe: the strip's width (the DS's edge column is pe on both counts)
// the first i of [i, end) whose column m + d i is solid (want) or not (!want), else end. Four fetches a step, independent so the
// GPU issues them together: one fragment a row leaves the pass bound by the fetches' latency (M2, 3x, 21:9, the lookout: 0.18 ms
// one at a time). A fetch past end - 1 reads end - 1 again (one already found unlike want)
int f_find(int m, int d, int y, int i, int end, bool want) {
  for (; i < end; i += 4) {
    int l = end - 1;
    bvec4 h = bvec4(f_solid(m + d * i, y) == want, f_solid(m + d * min(i + 1, l), y) == want,
                    f_solid(m + d * min(i + 2, l), y) == want, f_solid(m + d * min(i + 3, l), y) == want);
    if (h.x) return i;
    if (h.y) return i + 1;
    if (h.z) return i + 2;
    if (h.w) return i + 3;
  }
  return end;
}

int f_hole(int side, int y, int W, int n, int pe) {
  int m = side == 0 ? 0 : W - 1, d = side == 0 ? 1 : -1; // column i is m + d i
  if (!f_solid(m + d * pe, y)) return 0;
  int s = f_find(m, d, y, 0, pe, true); // (pe when none before the edge column)
  if (s == 0) return 0;
  for (int x = s; x < pe;) {
    int a = min(x + n, pe), t = f_find(m, d, y, x, 2 * a, false);
    if (t >= 2 * a) return a;
    x = f_find(m, d, y, t, pe, true); // the next run
  }
  return min(s + n, pe);
}

void main() {
  ivec2 sz = textureSize(uSamp, 0).xy; // the 3D layer: (256 + 2 E) N x 192 N
  int y = int(gl_FragCoord.y), n = sz.y / 192, W = sz.x, pe = int(uWide & 0xFFFFu) * n;
  oFill = uint(f_hole(0, y, W, n, pe)) | (uint(W - f_hole(1, y, W, n, pe)) << 16);
}
