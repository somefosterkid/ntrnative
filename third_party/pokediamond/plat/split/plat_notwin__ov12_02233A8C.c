#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "../notwin/ov12_02233A8C.h"

void ov12_022339B8(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2);
void *ov12_02233A08(SpriteSystem *param0, SpriteManager *param1, int param2);
ManagedSprite *ov12_02233884(PaletteData *param0, SpriteSystem *param1, SpriteManager *param2, UnkStruct_ov12_02233A8C_1 *param3, int param4);

void ov12_02233A8C(UnkStruct_ov12_02233A8C *param0, UnkStruct_ov12_02233A8C_2 *param1)
{
    int v0;

    ov12_022339B8(param0->unk_50, param0->unk_18, param0->unk_1C);

    for (v0 = 0; v0 < (1 + 2); v0++) {
        param0->unk_B4[v0] = ov12_02233A08(param0->unk_18, param0->unk_1C, v0);
        param0->unk_A8[v0] = ov12_02233884(param0->unk_50, param0->unk_18, param0->unk_1C, &param1->unk_D0[v0], v0);
    }
}
