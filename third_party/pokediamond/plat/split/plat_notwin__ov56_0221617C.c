/* ov56_0221617C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "appearance.h"
#include "sound.h"
#include "sound_playback.h"
#include "sound_system.h"

#include "../notwin/ov56_02215EA4.h"

s32 ov56_02211EA4(u8);
s32 ov56_0221341C(void *);

void ov56_0221617C(UnkStruct_ov56_0221617C *arg0, u8 arg1) {
    UnkStruct_ov56_0221617C_1 *temp_r1;

    temp_r1 = arg0->unk_04;
    if (temp_r1->unk_1B != arg1) {
        temp_r1->unk_1B = arg1;
        if ((ov56_02211EA4(arg1) == 0) && (arg1 != 8)) {
            if (arg1 == 1) {
                Sound_FadeOutBGM(0, 0x1E);
            } else if (arg1 == 0x10) {
                Sound_SetInitialVolumeForSequence(0x497U, 0x5A);
                Sound_FadeVolumeForHandle(SOUND_HANDLE_TYPE_BGM, 0x12, 0);
                Sound_FadeInBGM(0x7F, 0x1E, BGM_FADE_IN_TYPE_FROM_CURRENT);
            }
        }
    }
    Appearance_GetIndex((s32) arg0->unk_04, 0x24);
    ov56_0221341C(arg0);
}
