/* GTSApplication_Trade_Exit: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov80_02235E08.h"

s32 ov80_0222E7B0(void *);

s32 GTSApplication_Trade_Exit(UnkStruct_ov80_02236188 *arg0) {
    Heap_Free(arg0->unk_1000);
    Heap_Free(arg0->unk_C8);
    ov80_0222E7B0(arg0);
    return 1;
}
