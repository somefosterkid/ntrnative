#include <nitro.h>
#include "palette.h"
#include "sprite_system.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_0222DD20.h"

u32 MoveTable_LoadParam(int move, int param);
void ov12_022334A4(SpriteSystem *param0, SpriteManager *param1);
void ov12_022333F8(SpriteSystem *param0, SpriteManager *param1);
void ov12_02240E34(SpriteSystem *param0, SpriteManager *param1, int param2, int param3);
void ov12_02240E00(SpriteSystem *param0, SpriteManager *param1, int param2, int param3, int param4);

void ov12_0222DE30(UnkStruct_ov12_0222DD20 *param0)
{
    SpriteSystem_LoadPaletteBuffer(param0->unk_0C.unk_50, 3, param0->unk_0C.unk_18, param0->unk_0C.unk_1C, 46, 4, 0, 3, NNS_G2D_VRAM_TYPE_2DSUB, 33007);
    SpriteSystem_LoadPaletteBuffer(param0->unk_0C.unk_50, 3, param0->unk_0C.unk_18, param0->unk_0C.unk_1C, 46, 9, 0, 1, NNS_G2D_VRAM_TYPE_2DSUB, 33008);

    ov12_022334A4(param0->unk_0C.unk_18, param0->unk_0C.unk_1C);
    ov12_022333F8(param0->unk_0C.unk_18, param0->unk_0C.unk_1C);
    ov12_02240E34(param0->unk_0C.unk_18, param0->unk_0C.unk_1C, 33012, 33012);

    {
        int v0, moveContestType, v2;

        for (v0 = 0; v0 < 4; v0++) {
            /* 54 = D/P MON_DATA_MOVE1, 11 = D/P MOVEATTRIBUTE_CONTEST_TYPE */
            v2 = Pokemon_GetValue(param0->unk_00->unk_00[param0->unk_00->unk_123], 54 + v0, NULL);

            if (v2 != 0) {
                moveContestType = MoveTable_LoadParam(v2, 11);
            } else {
                moveContestType = 0;
            }

            ov12_02240E00(param0->unk_0C.unk_18, param0->unk_0C.unk_1C, NNS_G2D_VRAM_TYPE_2DSUB, moveContestType, 33014 + v0);
        }
    }
}
