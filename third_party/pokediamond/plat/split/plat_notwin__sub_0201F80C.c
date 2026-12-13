/* sub_0201F80C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/sub_0201F80C.h"

void sub_0201F80C(UnkStruct_sub_0201F80C *arg0, s8 arg1) {
    if (arg0 == NULL) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_18 = arg1;
}
