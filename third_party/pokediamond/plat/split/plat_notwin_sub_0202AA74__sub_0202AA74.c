#include "pch/global_pch.h"
#define ErrorHandling_AssertFail GF_AssertFail
/* sub_0202AA74: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "struct_defs/special_encounter.h"

u8 sub_0202AA74(SpecialEncounter *speEnc, u8 slot) {
    if ((u32) slot >= 3U) {
        ErrorHandling_AssertFail();
    }
    return speEnc->roamers[slot].active;
}
