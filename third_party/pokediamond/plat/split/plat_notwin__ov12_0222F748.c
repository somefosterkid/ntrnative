#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "../notwin/ov12_0222F748.h"

void ov12_0223988C(SpriteSystem *param0, SpriteManager *param1);
void ov12_022316F8(SpriteSystem *param0, SpriteManager *param1, PaletteData *param2, int param3, int param4, int param5, int param6);
void ov12_022317C8(void *param0, SpriteSystem *param1, SpriteManager *param2, int param3, int param4, int param5, int param6, int param7, int param8, int param9, int param10);

void ov12_0222F748(UnkStruct_ov12_0222F748 *param0)
{
    SpriteSystem_LoadPaletteBuffer(param0->unk_50, 2, param0->unk_28, param0->unk_2C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_OBJ, 7, FALSE, 3, NNS_G2D_VRAM_TYPE_2DMAIN, 33001);

    ov12_0223988C(param0->unk_28, param0->unk_2C);
    ov12_022316F8(param0->unk_28, param0->unk_2C, param0->unk_50, 33001, -1, 33001, 33001);
    ov12_022317C8(param0->unk_B4, param0->unk_28, param0->unk_2C, 33001, 33001, 33001, 33001, 0, 200, 3, 50000);
}
