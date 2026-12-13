/* ov84_021D7AC8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gx_layers.h"
#include "nitro/gx/g3x.h"
#include "nnsys/g3d/util.h"
#include "nnsys/gfd/VramManager/gfd_FramePlttVramMan.h"
#include "nnsys/gfd/VramManager/gfd_FrameTexVramMan.h"

void ov84_021D7AC8(void) {
    NNS_G3dInit();
    G3X_InitMtxStack();
    *(u16 *)0x04000060 &= 0xFFFFCFFD;
    *(u16 *)0x04000060 = 0x10 | (*(u16 *)0x04000060 & 0xFFFFCFFF);
    *(u16 *)0x04000060 &= 0xCFFB;
    *(u16 *)0x04000060 &= 0xCFF7;
    G3X_SetClearColor(0U, 0, (s32) (0xFFFFCFFDU >> 0x11), 0x3F, 0);
    (*(volatile s32 *)0x04000540) = 2;
    (*(volatile s32 *)0x04000580) = 0xBFFF0000;
    NNS_GfdInitFrmTexVramManager(1U, 1);
    NNS_GfdInitFrmPlttVramManager(0x4000U, 1);
    GXLayers_EngineAToggleLayers(1U, 1U);
    *(u16 *)0x04000008 = 1 | (*(u16 *)0x04000008 & ~3);
}
