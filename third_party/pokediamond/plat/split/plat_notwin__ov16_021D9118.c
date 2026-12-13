/* PokedexGraphics_InitSpeciesLabelGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "nnsys/g2d/g2d_Image.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"

#include "../notwin/ov16_021D9118.h"

void PokedexGraphics_InitSpeciesLabelGraphics(UnkStruct_ov16_021D9118_1 *arg0, UnkStruct_ov16_021D9118 *arg1, enum HeapID arg2) {
    SpriteResource *temp_r0;
    SpriteResource *temp_r0_2;

    temp_r0 = SpriteResourceCollection_AddTiles(arg1->unk_00, NARC_INDEX_RESOURCE__ENG__ZUKAN__ZUKAN, 0x4E, 1, 0xBB8, NNS_G2D_VRAM_TYPE_2DMAIN, arg2);
    arg0->unk_0C = temp_r0;
    SpriteTransfer_RequestCharAtEnd(temp_r0);
    SpriteResource_ReleaseData(arg0->unk_0C);
    temp_r0_2 = SpriteResourceCollection_AddPalette(arg1->unk_04, NARC_INDEX_RESOURCE__ENG__ZUKAN__ZUKAN, 3, 0, 0xBB8, NNS_G2D_VRAM_TYPE_2DMAIN, 1, arg2);
    arg0->unk_10 = temp_r0_2;
    SpriteTransfer_RequestPlttFreeSpace(temp_r0_2);
    SpriteResource_ReleaseData(arg0->unk_10);
    arg0->unk_14 = SpriteResourceCollection_Add(arg1->unk_08, NARC_INDEX_RESOURCE__ENG__ZUKAN__ZUKAN, 0x4C, 1, 0xBB8, SPRITE_RESOURCE_CELL, arg2);
    arg0->unk_18 = SpriteResourceCollection_Add(arg1->unk_0C, NARC_INDEX_RESOURCE__ENG__ZUKAN__ZUKAN, 0x4D, 1, 0xBB8, SPRITE_RESOURCE_ANIM, arg2);
}
