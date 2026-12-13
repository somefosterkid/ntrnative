/* ov80_02234640: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (ld6), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"

#include "../notwin/ov80_022345D0.h"

extern s16 ov80_02237498[];
extern s16 ov80_0223749A[];

void ov80_02234640(UnkStruct_ov80_02234640 *arg0, s32 arg1) {
    if (arg1 >= 0xC) {
        ErrorHandling_AssertFail();
    }
    arg0->unk_03 = ov80_02237498[arg1 * 4];
    arg0->unk_04 = ov80_0223749A[arg1 * 4];
}
