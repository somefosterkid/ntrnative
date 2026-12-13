/* ov56_022121C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "char_transfer.h"
#include "message.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "string_template.h"
#include "system.h"

#include "../notwin/ov56_02212084.h"

void ov56_022121C4(UnkStruct_ov56_022121C4 *arg0) {
    s32 i;

    SetVBlankCallback(NULL, NULL);
    SpriteTransfer_GetImageProxy(arg0->unk_2C0);
    SpriteTransfer_ResetPlttTransfer(arg0->unk_2C4);
    for (i = 0; i < 4; i++) {
        SpriteResourceCollection_Delete(arg0->unk_2B0[i]);
    }
    SpriteList_Delete(arg0->unk_184);
    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
    ov56_0221295C(arg0);
    ov56_02212540(arg0->unk_C0);
    MessageLoader_Free(arg0->unk_D0);
    MessageLoader_Free(arg0->unk_CC);
    StringTemplate_Free(arg0->unk_C8);
}
