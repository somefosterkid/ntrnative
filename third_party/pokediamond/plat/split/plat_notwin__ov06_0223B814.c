/* ov06_0223B814: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov06_0223B744.h"

void ov06_0223B814(UnkStruct_ov06_0223B814 *arg0) {
    if (arg0->unk_14 != 2) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_14 = 3;
}
