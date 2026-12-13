/* GTSDeposit_FreeState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "string_gf.h"

#include "../notwin/ov80_02233684.h"

void GTSDeposit_FreeState(UnkStruct_ov80_02233684 *arg0) {
    Heap_Free(arg0->unk_FE0->unk_14);
    Heap_Free(arg0->unk_FE0->unk_18);
    Heap_Free(arg0->unk_FE0);
    String_Free(arg0->unk_B4C);
    String_Free(arg0->unk_B50);
}
