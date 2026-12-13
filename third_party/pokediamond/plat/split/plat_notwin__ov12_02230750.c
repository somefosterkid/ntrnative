#include <nitro.h>
#include "palette.h"
#include "sprite_system.h"
#include "../notwin/ov12_02230A98.h"

void ov12_0223C320(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223C450(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223C668(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223C6DC(UnkStruct_ov12_02230A98_6 *param0, SpriteSystem *param1, SpriteManager *param2);
void ov12_0223C734(UnkStruct_ov12_02230A98_6 *param0);
void ov12_0223CA44(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223CAB8(UnkStruct_ov12_02230A98_6 *param0, SpriteSystem *param1, SpriteManager *param2);
void ov12_0223E2B8(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223E32C(UnkStruct_ov12_02230A98 *param0, SpriteSystem *param1, SpriteManager *param2);
void ov12_0223CB54(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223CBC8(UnkStruct_ov12_02230A98_6 *param0, SpriteSystem *param1, SpriteManager *param2);
void ov12_0223CD40(SpriteSystem *param0, SpriteManager *param1);
void ov12_0223CDB4(UnkStruct_ov12_02230A98_6 *param0, SpriteSystem *param1, SpriteManager *param2);
void ov12_0223CDBC(SpriteSystem *param0, SpriteManager *param1);

void ov12_02230750(UnkStruct_ov12_02230A98 *param0)
{
    SpriteSystem_LoadPaletteBuffer(param0->unk_14.unk_90, 2, param0->unk_14.unk_58, param0->unk_14.unk_5C, 46, 6, 0, 8, NNS_G2D_VRAM_TYPE_2DMAIN, 33001);

    ov12_0223C320(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223C450(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223C668(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223C6DC(&param0->unk_14, param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223C734(&param0->unk_14);
    ov12_0223CA44(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223CAB8(&param0->unk_14, param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223E2B8(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223E32C(param0, param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223CB54(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223CBC8(&param0->unk_14, param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223CD40(param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223CDB4(&param0->unk_14, param0->unk_14.unk_58, param0->unk_14.unk_5C);
    ov12_0223CDBC(param0->unk_14.unk_58, param0->unk_14.unk_5C);
}
