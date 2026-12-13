/* Sprite_CreateVRamCellAnim: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nnsys/g2d/fmt/g2d_Anim_data.h"
#include "nnsys/g2d/fmt/g2d_Cell_data.h"
#include "nnsys/g2d/g2d_CellAnimation.h"
#include "nnsys/g2d/g2d_CellTransferManager.h"
#include "nnsys/g2d/g2d_Image.h"
#include "nnsys/g2d/load/g2d_NAN_load.h"

#include "../notwin/sub_0202052C.h"

void Sprite_CreateVRamCellAnim(UnkStruct_Sprite_CreateVRamCellAnim_1 *arg0, UnkStruct_Sprite_CreateVRamCellAnim_2 *arg1) {
    NNSG2dAnimSequenceData *sp18;
    u32 temp_r7;
    UnkStruct_Sprite_CreateVRamCellAnim *temp_r4;
    UnkStruct_Sprite_CreateVRamCellAnim_3 *temp_r5;

    temp_r4 = (struct UnkStruct_Sprite_CreateVRamCellAnim *)((u8 *)arg1 + 0x40);
    temp_r4->unk_5C = NNS_G2dGetNewCellTransferStateHandle();
    temp_r5 = arg0->unk_04;
    sp18 = NNS_G2dGetAnimSequenceByIdx(temp_r4->unk_04, 0U);
    temp_r7 = NNS_G2dGetImageLocation(&arg1->unk_B4, NNS_G2D_VRAM_TYPE_2DMAIN);
    NNS_G2dInitCellAnimationVramTransfered((struct NNSG2dCellAnimation *)((u8 *)temp_r4 + 8), sp18, arg1->unk_40, temp_r4->unk_5C, -1U, temp_r7, NNS_G2dGetImageLocation(&arg1->unk_B4, NNS_G2D_VRAM_TYPE_2DSUB), temp_r5->unk_14, NULL, temp_r5->unk_10);
}
