/* ov12_02233EEC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "error_handling.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/ov12_02233EEC.h"

extern SpriteTemplate ov12_02245370;

void ov12_02233EEC(UnkStruct_ov12_02233EEC *arg0, s32 arg1) {
    if (arg0->unk_C0 != NULL) {
        ErrorHandling_AssertFail();
    }
    SpriteSystem_LoadCharResObj(arg0->unk_18, arg0->unk_1C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x14, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 0x80ED);
    SpriteSystem_LoadCellResObj(arg0->unk_18, arg0->unk_1C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x13, 1, 0x80ED);
    SpriteSystem_LoadAnimResObj(arg0->unk_18, arg0->unk_1C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 0x12, 1, 0x80ED);
    arg0->unk_C0 = SpriteSystem_NewSprite(arg0->unk_18, arg0->unk_1C, &ov12_02245370);
    Sprite_TickFrame(arg0->unk_C0->sprite);
    ManagedSprite_SetPositionXY(arg0->unk_C0, (s16) ((arg1 << 5) + 0x60), 0x38);
}
