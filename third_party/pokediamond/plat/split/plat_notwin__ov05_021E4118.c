/* ov05_021E4118: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/gx/gx_load.h"
#include "nitro/os/ARM9/cache.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"

void ov05_021E4118(Sprite *arg0, void *arg1, u32 arg2) {
    NNSG2dImageProxy *temp_r6;

    temp_r6 = Sprite_GetImageProxy(arg0);
    DC_FlushRange(arg1, arg2);
    GX_LoadOBJ(arg1, NNS_G2dGetImageLocation(temp_r6, NNS_G2D_VRAM_TYPE_2DMAIN), arg2);
}
