/* sub_0204AC54: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sound.h"

s32 FieldBGM_GetFadeOutAndWaitFrames(s32, s32, s32 *, s32 *);

s32 sub_0204AC54(s32 arg0, u16 arg1, s32 arg2) {
    s32 spC;
    s32 sp8;

    if (Sound_IsBGMFixed() == 1) {
        return 0;
    }
    if (arg1 == Sound_Impl_GetCurrentBGM(arg0)) {
        return 0;
    }
    Sound_ClearBGMPauseFlags();
    FieldBGM_GetFadeOutAndWaitFrames(arg0, arg2, &spC, &sp8);
    Sound_FadeOutAndPlayBGM(4U, arg1, spC, sp8, 1U, NULL);
    return 1;
}
