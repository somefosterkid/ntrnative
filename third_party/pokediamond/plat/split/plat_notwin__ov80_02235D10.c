/* ov80_02235D10: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "heap.h"

#include "../notwin/ov80_02235D10.h"

void ov80_02235D10(UnkStruct_ov80_02235D10 *arg0) {
    if (arg0->unk_FEC != 0) {
        Heap_Free(arg0->unk_FF8);
        Heap_Free(arg0->unk_FF0);
    }
}
