/* WaitABPressBeforeFadeOut: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sound_playback.h"
#include "system.h"

s32 WaitABPressBeforeFadeOut(void) {
    if (3 & gSystem.pressedKeys) {
        Sound_PlayEffect(0x5DCU);
        return 0x1B;
    }
    return 0x15;
}
