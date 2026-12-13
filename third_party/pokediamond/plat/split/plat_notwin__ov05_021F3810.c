/* ov05_021F3810: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "heap.h"

#include "../notwin/ov05_021F37E0.h"

void ov05_021F3810(UnkStruct_ov05_021F3810 *arg0, s32 arg1) {
    u32 temp_r5;
    void *temp_r0;

    arg0->unk_04 = arg1;
    temp_r5 = arg1 * 0x60;
    temp_r0 = Heap_Alloc(arg0->unk_00, temp_r5);
    arg0->unk_0C = temp_r0;
    if (temp_r0 == NULL) {
        ErrorHandling_AssertFail();
    }
    memset(arg0->unk_0C, 0, temp_r5);
}
