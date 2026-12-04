/* port/gpu: the programs' uniforms, one std140 block (shaders/g00_head.glsl's GpuU: the same fields in the same order; the
 * arrays' elements and the vec4 are 16 bytes apart, the scalars 4). A pass fills the fields its program reads and hands the
 * whole to the API: gpu_gl_uniforms (a uniform buffer at binding 0), the Metal core (buffer 0). No GL here: the Metal core
 * includes it. */
#ifndef GPU_UNI_H
#define GPU_UNI_H

#include <stdint.h>

typedef struct GpuU {
  uint32_t uEdgeCol[8][4]; /* [i][0] */
  uint32_t uFogTab[32][4]; /* [i][0] */
  float aMetrics[4];
  int32_t uScale, uSnap, uBandRows;
  uint32_t uDisp3d, uSwap, uClearColor, uClearDepth, uAlphaRef;
  int32_t uTilesX, uTileW;
  uint32_t uFlat, uFilter, uClrOff;
  int32_t uStage;
  uint32_t uFogColor, uFogOffset, uEdgeFine;
  int32_t cScale, cScale3d;
  uint32_t cHave3d, cSmaaOn, cCompose, cATop, cObjOn, cPrios, cBld;
  int32_t cEva, cEvb, cEvy;
  uint32_t cBackdrop;
  int32_t cHofs;
  uint32_t cBright;
  int32_t uNFind;
  uint32_t uZero;
  int32_t uFirst, uPart, uN, uR;
  float aLuma;
  uint32_t uHiPrec;
  /* pass C: a captured bank shown as a BG at N x (g07_set_capbg) */
  uint32_t cCapBg;
  int32_t cCapOx, cCapOy, cCapY0, cCapY1;
  uint32_t cCapSer;
  uint32_t uExp;  /* pass R: GpuOptions.exp (GPU_EXP_*) */
  uint32_t uWide; /* widescreen: bits 0-15 DS pixels added on each side of the 3D layer, 16-31 of pass C's output */
  uint32_t cWideFill; /* pass C: widescreen's fill of the side strips' holes (g07_set_fill): 0 off, 1 mirrored, 2 black */
  uint32_t uPad0, uPad1, uPad2; /* (unused: the block a multiple of 16 bytes, as std140 may round its size up) */
} GpuU;

_Static_assert(sizeof(GpuU) == 864, "GpuU: std140 layout of shaders/g00_head.glsl's block");

#endif
