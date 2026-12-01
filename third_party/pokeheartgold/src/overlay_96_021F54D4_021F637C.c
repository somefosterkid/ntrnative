#include "global.h"
#include "overlay_96_unk_struct_ov96_021_f5018.h"

#include <nnsys/g3d.h>

#include "camera.h"
#include "unk_02026E30.h"

void ov96_021F61C8(UnkStruct_ov96_021F5018 *param_1);

void ov96_021F637C(UnkStruct_ov96_021F5018 *param_1);

void ov96_021F637C(UnkStruct_ov96_021F5018 *param_1) {
    Thunk_G3X_Reset();
    Camera_PushLookAtToNNSGlb();
    ov96_021F61C8(param_1);
    RequestSwap3DBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
    return;
}

// asm-only on the DS (overlay_96_021F54D4_021F61C8.s); C body for the port.
// Draws the water surface: a 128-step strip of vertex pairs, heights from unk_1A0[0], colour cycling mod 31.
// The DS code keeps the colour counters in globals (ov96_0221E5A0 / ov96_0221DC10) that nothing else reads.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021F61C8(UnkStruct_ov96_021F5018 *param_1) {
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    u32 cmd;
    u32 vtx[2];
    s32 b = 0;
    s32 g = 10;
    s32 r = 20;
    s32 i;

    NNS_G3dGeBufferOP_N(G3OP_MTX_SCALE, (u32 *)&scale, 3);
    cmd = 0x310081;
    NNS_G3dGeBufferOP_N(G3OP_POLYGON_ATTR, &cmd, 1);
    cmd = 0xbf;
    NNS_G3dGeBufferOP_N(G3OP_COLOR, &cmd, 1);
    NNS_G3dGlbFlushP();
    cmd = 3;
    NNS_G3dGeBufferOP_N(G3OP_BEGIN, &cmd, 1);
    vtx[0] = 0xe000;
    vtx[1] = 0;
    NNS_G3dGeBufferOP_N(G3OP_VTX_16, vtx, 2);
    vtx[0] = 0xe800e000;
    vtx[1] = 0;
    NNS_G3dGeBufferOP_N(G3OP_VTX_16, vtx, 2);
    for (i = 1; i <= 128; i++) {
        f32 x = (f32)(((double)(f32)i - 64.0) * 4.0 / 128.0);

        vtx[0] = (u16)(s32)(x * 4096.0f) | ((u32)(u16)(s16)param_1->unk_1A0[0][i - 1] << 16);
        vtx[1] = 0;
        NNS_G3dGeBufferOP_N(G3OP_VTX_16, vtx, 2);
        vtx[0] = (u16)(s32)(x * 4096.0f) | 0xe8000000;
        vtx[1] = 0;
        NNS_G3dGeBufferOP_N(G3OP_VTX_16, vtx, 2);
        cmd = (u16)(b | (g << 5) | (r << 10));
        NNS_G3dGeBufferOP_N(G3OP_COLOR, &cmd, 1);
        b = (b + 1) % 31;
        g = (g + 1) % 31;
        r = (r + 1) % 31;
    }
    vtx[0] = 0xe000;
    vtx[1] = 0;
    NNS_G3dGeBufferOP_N(G3OP_VTX_16, vtx, 2);
    vtx[0] = 0xe800e000;
    vtx[1] = 0;
    NNS_G3dGeBufferOP_N(G3OP_VTX_16, vtx, 2);
    NNS_G3dGeBufferOP_N(G3OP_END, NULL, 0);
}
#endif
