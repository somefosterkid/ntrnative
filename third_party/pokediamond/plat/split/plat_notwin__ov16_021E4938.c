/* ov16_021E4938: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sound_playback.h"
#include "system.h"

#include "../notwin/ov16_021E4938.h"

void ov16_021E4938(s32 arg0, s32 arg1, UnkStruct_ov16_021E4938 *arg2) {
    UnkStruct_ov16_021E4938_1 *temp_r4;

    temp_r4 = arg2->unk_04;
    if (arg1 == 0) {
        Sound_PlayEffect(0x5DDU);
        temp_r4->unk_20 = 1;
        temp_r4->unk_08 = (s32) (gSystem.touchX - temp_r4->unk_00);
        temp_r4->unk_0C = (s32) (gSystem.touchY - temp_r4->unk_04);
    }
}
