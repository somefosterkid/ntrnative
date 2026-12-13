/* ov17_021D82B8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"

#include "../notwin/ov17_021D81A0.h"

void ov17_021D82B8(UnkStruct_ov17_021D82B8 *arg0, enum HeapID arg1) {
    arg0->unk_28 = LoadMemberFromNARC(NARC_INDEX_GRAPHIC__IMAGECLIP, 0xEBU, 0, arg1, 0);
}
