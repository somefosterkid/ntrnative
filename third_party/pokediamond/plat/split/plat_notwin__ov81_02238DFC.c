/* ov81_02238DFC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/gx/g3.h"
#include "nitro/gx/g3x.h"
#include "nnsys/g2d/g2d_Softsprite.h"
#include "nnsys/g3d/gecom.h"
#include "pokemon_sprite.h"
#include "unk_0202419C.h"

#include "../notwin/ov81_02238DFC.h"

s32 Trade3DScene_Render(s32);

void ov81_02238DFC(UnkStruct_ov81_02238DFC *arg0) {
    u32 sp0;

    G3X_Reset();
    NNS_G3dGeBufferOP_N(0x11U, NULL, 0U);
    NNS_G3dGeFlushBuffer();
    NNS_G2dSetupSoftwareSpriteCamera();
    PokemonSpriteManager_UpdateCharAndPltt(arg0->unk_0C);
    PokemonSpriteManager_DrawSprites(arg0->unk_0C);
    sp0 = 1;
    NNS_G3dGeBufferOP_N(0x12U, &sp0, 1U);
    Trade3DScene_Render(arg0->unk_5C);
    G3_RequestSwapBuffers(GX_SORTMODE_AUTO, GX_BUFFERMODE_Z);
}
