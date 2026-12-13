/* DressUpPhoto_SetLanguageAndMagic: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "global/pm_version.h"

#include "../notwin/sub_0202729C.h"

void DressUpPhoto_SetLanguageAndMagic(UnkStruct_sub_020272D4 *arg0) {
    s32 temp_r1;
    s32 var_r0;

    temp_r1 = arg0->unk_00;
    if ((temp_r1 == 0x1234) || (temp_r1 == 0x2345)) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if (var_r0 == 0) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_00 = 0x2345;
    arg0->unk_71 = (u8) gGameLanguage;
}
