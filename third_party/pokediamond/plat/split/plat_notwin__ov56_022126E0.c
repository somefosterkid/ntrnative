/* ov56_022126E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g2d/g2d_OAM.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"

#include "../notwin/ov56_0221269C.h"

void ov56_022126E0(UnkStruct_ov56_022126E0 *arg0) {
    int i;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 0x7E, 0, 0x20, 0, 0x7E, 0, 0x20, 0x36);
    arg0->unk_184 = SpriteList_InitRendering(0x1E, &arg0->unk_188, 0x36);
    SetSubScreenViewRect(&arg0->unk_188, 0, 0x100000);
    for (i = 0; i < 4; i++) {
        arg0->unk_2B0[i] = SpriteResourceCollection_New(2, i, 0x36);
    }
    arg0->unk_2C0[0] = SpriteResourceCollection_AddTiles(arg0->unk_2B0[0], 0x5C, 7, 0, 0, 1, 0x36);
    arg0->unk_2C0[1] = SpriteResourceCollection_AddPalette(arg0->unk_2B0[1], 0x5C, 8, 0, 0, 1, 7, 0x36);
    arg0->unk_2C0[2] = SpriteResourceCollection_Add(arg0->unk_2B0[2], 0x5C, 1, 0, 0, 2, 0x36);
    arg0->unk_2C0[3] = SpriteResourceCollection_Add(arg0->unk_2B0[3], 0x5C, 0, 0, 0, 3, 0x36);
    SpriteTransfer_RequestChar(arg0->unk_2C0[0]);
    SpriteTransfer_RequestPlttWholeRange(arg0->unk_2C0[1]);
}
