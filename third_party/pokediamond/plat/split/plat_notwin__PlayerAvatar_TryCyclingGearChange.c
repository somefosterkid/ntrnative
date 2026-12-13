/* PlayerAvatar_TryCyclingGearChange: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "billboard.h"
#include "nitro/fx/fx.h"
#include "sound_playback.h"

s32 PlayerAvatar_GetPlayerSaveDataUnk0(Billboard *);
s32 PlayerAvatar_SetPlayerSaveDataUnk0(Billboard *, s32);

void PlayerAvatar_TryCyclingGearChange(Billboard *arg0, s32 arg1) {
    s32 var_r4;

    if ((Billboard_GetRotMatrix(arg0) == (MtxFx33 *)1) && (2 & arg1)) {
        var_r4 = 1;
        if (PlayerAvatar_GetPlayerSaveDataUnk0(arg0) == 1) {
            var_r4 = 0;
        }
        PlayerAvatar_SetPlayerSaveDataUnk0(arg0, var_r4);
        if (var_r4 == 0) {
            Sound_PlayEffect(0x61CU);
            return;
        }
        Sound_PlayEffect(0x619U);
    }
}
