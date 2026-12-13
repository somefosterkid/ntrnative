/* ov17_021D7828: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov17_021D77D4.h"

s32 ov17_021D7E58(void *);
s32 ov17_021D8058(void *);
s32 ov17_021D80B4(void *);
s32 ov17_021D816C(void *);
s32 ov17_021D82D4(void);
s32 ov17_021D834C(void *);

void ov17_021D7828(UnkStruct_ov17_021D7828 *arg0) {
    ov17_021D82D4();
    ov17_021D7E58(arg0);
    ov17_021D8058(arg0);
    Heap_Free(arg0->unk_38);
    ov17_021D834C(arg0);
    ov17_021D816C(arg0);
    ov17_021D80B4(arg0);
    Heap_Free(arg0->unk_04);
    arg0->unk_04 = NULL;
    Heap_Free(arg0->unk_10);
    arg0->unk_10 = NULL;
}
