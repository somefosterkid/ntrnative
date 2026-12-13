/* sub_0201F8E0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_0201F86C.h"

s32 sub_0201F8E0(UnkStruct_sub_0201F8E0 *arg0) {
    if (arg0 == NULL) {
        ErrorHandling_AssertFail();
    }
    return arg0->unk_7C;
}
