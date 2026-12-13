/* Sprite_CreateMultiCellAnim: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "nnsys/g2d/fmt/g2d_Anim_data.h"
#include "nnsys/g2d/fmt/g2d_Cell_data.h"
#include "nnsys/g2d/fmt/g2d_MultiCell_data.h"
#include "nnsys/g2d/g2d_CellAnimation.h"
#include "nnsys/g2d/g2d_MultiCellAnimation.h"
#include "nnsys/g2d/g2d_Node.h"
#include "nnsys/g2d/load/g2d_NAN_load.h"

#include "../notwin/sub_0202052C.h"

void Sprite_CreateMultiCellAnim(UnkStruct_Sprite_CreateMultiCellAnim_1 *arg0, u32 arg1) {
    NNSG2dAnimSequenceData *spC;
    u16 temp_r0;
    UnkStruct_Sprite_CreateMultiCellAnim *temp_r4;

    temp_r4 = (struct UnkStruct_Sprite_CreateMultiCellAnim *)((u8 *)arg0 + 0x40);
    spC = NNS_G2dGetAnimSequenceByIdx(temp_r4->unk_6C, 0U);
    temp_r0 = NNS_G2dGetMCBankNumNodesRequired(temp_r4->unk_68);
    temp_r4->unk_70 = Heap_Alloc(arg1, 0x28 * temp_r0);
    temp_r4->unk_74 = Heap_Alloc(arg1, 0x54 * temp_r0);
    NNS_G2dInitMCAnimation((struct NNSG2dMultiCellAnimation *)((u8 *)temp_r4 + 8), temp_r4->unk_70, temp_r4->unk_74, temp_r0, temp_r4->unk_04, arg0->unk_40, temp_r4->unk_68);
    NNS_G2dSetAnimSequenceToMCAnimation((struct NNSG2dMultiCellAnimation *)((u8 *)temp_r4 + 8), spC);
}
