/* ov73_021D856C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "heap.h"

#include "../notwin/ov73_021D8458.h"

void ov73_021D856C(UnkStruct_ov73_021D856C *arg0) {
    if (arg0->unk_152C == NULL) {
        ErrorHandling_AssertFail();
    }
    Heap_Free(arg0->unk_152C);
    arg0->unk_152C = NULL;
}
