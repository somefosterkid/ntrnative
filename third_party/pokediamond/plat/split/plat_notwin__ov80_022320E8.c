/* GTSSelectMon_FreeState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"
#include "string_gf.h"

#include "../notwin/ov80_02231CBC.h"

void GTSSelectMon_FreeState(UnkStruct_ov80_022320E8 *arg0) {
    Heap_Free(arg0->unk_1004);
    String_Free(arg0->unk_B44);
    String_Free(arg0->unk_B4C);
    String_Free(arg0->unk_B48);
    String_Free(arg0->unk_B50);
}
