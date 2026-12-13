/* ov80_02236350: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/ov80_02236350.h"

s32 ov80_0222E7B0(void *);
s32 GTSWFCInit_CleanupBackground(s32);
s32 GTSWFCInit_CleanupWindows(void *);
s32 GTSWFCInit_CleanupStrings(void);

s32 ov80_02236350(UnkStruct_ov80_02236350 *arg0) {
    GTSWFCInit_CleanupStrings();
    GTSWFCInit_CleanupWindows(arg0);
    GTSWFCInit_CleanupBackground(arg0->unk_04);
    ov80_0222E7B0(arg0);
    if (arg0->unk_14 == 0) {
        return 5;
    }
    return 1;
}
