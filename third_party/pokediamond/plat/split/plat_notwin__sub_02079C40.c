/* sub_02079C40: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/narc.h"
#include "heap.h"
#include "narc.h"
#include "nnsys/g2d/fmt/g2d_Screen_data.h"
#include "nnsys/g2d/load/g2d_NSC_load.h"

void *sub_02079C40(NARC *arg0, enum NarcID arg1, s32 arg2, NNSG2dScreenData **arg3, u32 arg4) {
    void *temp_r0;

    temp_r0 = Heap_Alloc(arg4, NARC_GetMemberSizeByIndexPair(arg1, arg2));
    NARC_ReadWholeMember(arg0, (u32) arg2, temp_r0);
    NNS_G2dGetUnpackedScreenData(temp_r0, arg3);
    return temp_r0;
}
