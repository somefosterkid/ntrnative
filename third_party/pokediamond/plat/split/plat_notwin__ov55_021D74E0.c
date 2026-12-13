/* ov55_021D74E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"

#include "../notwin/overlay_55.h"

s32 ov55_021D7BF0(void);
s32 ov55_021D7C20(void *);
s32 ov55_021D7DA0(void *);
u16 *sub_02053708(enum HeapID heapID);

void ov55_021D74E0(UnkStruct_ov55_021D74E0 *arg0) {
    ov55_021D7BF0();
    ov55_021D7C20(arg0);
    ov55_021D7DA0(arg0);
    arg0->unk_3AC = sub_02053708(HEAP_ID_52);
}
