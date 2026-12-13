/* ov06_02249018: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov06_02249018.h"

extern UnkStruct_ov06_02251738 ov06_02251738[];

void *ov06_02249018(void) {
    u32 temp_r0;

    temp_r0 = ov06_02248D00();
    if (temp_r0 > 8U) {
        ErrorHandling_AssertFail();
    }
    return &ov06_02251738[temp_r0 - 1];
}
