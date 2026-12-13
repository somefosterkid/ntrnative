/* ov84_021D8CEC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "heap.h"

#include "../notwin/ov84_021D8CEC.h"
#include "dpcall/SetLCRNGSeed.h"

s32 ov84_021D9044(void *);

s32 ov84_021D8CEC(UnkStruct_ov84_021D8CEC *arg0) {
    SetLCRNGSeed((Camera *) arg0->unk_DFC);
    ov84_021D9044(arg0);
    Heap_Free(arg0);
    return 1;
}
