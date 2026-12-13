#include <nitro.h>
#include "palette.h"
#include "sprite_system.h"
#include "../notwin/ov12_02233A8C.h"
#include "../notwin/ov12_02233EEC.h"
#include "../notwin/ov12_0222DD20.h"

void ov12_02235194(SpriteSystem *param0, SpriteManager *param1);
void ov12_022350F8(UnkStruct_ov12_0222DD20 *param0);
void ov12_02233A8C(UnkStruct_ov12_02233A8C *param0, UnkStruct_ov12_02233A8C_2 *param1);
void ov12_02233EEC(UnkStruct_ov12_02233EEC *param0, s32 param1);
void ov12_02233B04(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2);
void ov12_02233B7C(UnkStruct_ov12_02233A8C *param0);
void ov12_02233FAC(SpriteSystem *param0, SpriteManager *param1);
void ov12_022342A8(SpriteSystem *param0, SpriteManager *param1);

void ov12_0222DD20(UnkStruct_ov12_0222DD20 *param0)
{
    SpriteSystem_LoadPaletteBuffer(param0->unk_0C.unk_50, 2, param0->unk_0C.unk_18, param0->unk_0C.unk_1C, 46, 0, 0, 6, NNS_G2D_VRAM_TYPE_2DMAIN, 33001);
    SpriteSystem_LoadPaletteBuffer(param0->unk_0C.unk_50, 2, param0->unk_0C.unk_18, param0->unk_0C.unk_1C, 46, 9, 0, 1, NNS_G2D_VRAM_TYPE_2DMAIN, 33005);

    ov12_02235194(param0->unk_0C.unk_18, param0->unk_0C.unk_1C);
    ov12_022350F8(param0);
    ov12_02233A8C(&param0->unk_0C, param0->unk_00);
    ov12_02233EEC(&param0->unk_0C, param0->unk_00->unk_11E);
    ov12_02233B04(param0->unk_0C.unk_50, param0->unk_0C.unk_18, param0->unk_0C.unk_1C);
    ov12_02233B7C(&param0->unk_0C);
    ov12_02233FAC(param0->unk_0C.unk_18, param0->unk_0C.unk_1C);
    ov12_022342A8(param0->unk_0C.unk_18, param0->unk_0C.unk_1C);
}
