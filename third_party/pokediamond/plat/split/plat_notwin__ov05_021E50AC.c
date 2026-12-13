/* ov05_021E50AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "narc.h"
#include "overlay005/resource_heap.h"

#include "../notwin/ov05_021E506C.h"

void ov05_021E50AC(UnkStruct_ov05_021E50AC *arg0, u32 arg1, u32 arg2) {
    ResourceHeap_LoadMemberFromNARC(arg0->unk_28->unk_14, arg1, arg0->unk_20, arg2, 0);
}
