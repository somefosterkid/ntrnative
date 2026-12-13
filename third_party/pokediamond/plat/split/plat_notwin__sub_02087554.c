/* sub_02087554: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/unk_02086FA8.h"

s32 sub_02086E04(void *, s32);

s32 sub_02087554(UnkStruct_sub_02087554 *arg0) {
    s32 temp_r0;

    switch (arg0->unk_64) {
    case 0:
        arg0->unk_64++;
        break;
    case 1:
        temp_r0 = sub_02086E04(arg0, 1);
        if (temp_r0 == 1) {
            Sound_PlayEffect(0x714U);
            ManagedSprite_SetAnimationFrame(arg0->unk_6C, 3U);
            EggHatchParticleSystem_CreateEmitter(arg0->unk_40, 0);
        }
        if (temp_r0 == 2) {
            arg0->unk_60 = 0;
            arg0->unk_64++;
        }
        break;
    default:
        arg0->unk_64 = 0;
        arg0->unk_60 = 0;
        return 0;
    }
    return 1;
}
