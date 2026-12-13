/* ov17_021D7CC0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"

#include "../notwin/ov17_021D7C28.h"

s32 ov17_021D7F34(void *);
s32 ov17_021D80CC(void);

void ov17_021D7CC0(UnkStruct_ov17_021D7CC0 *arg0) {
    ov17_021D80CC();
    arg0->unk_38 = BgConfig_New(HEAP_ID_14);
    ov17_021D7F34(arg0);
}
