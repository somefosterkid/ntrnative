/* BillboardList_Remove: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_0201F86C.h"

void BillboardList_Remove(UnkStruct_sub_0201FB7C *arg0) {
    arg0->unk_B4->unk_B0 = (void *) arg0->unk_B0;
    arg0->unk_B0->unk_B4 = (void *) arg0->unk_B4;
}
