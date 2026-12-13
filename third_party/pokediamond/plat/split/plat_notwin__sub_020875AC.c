/* sub_020875AC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "inlines.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_020875AC.h"

s32 sub_02086E04(UnkStruct_sub_020875AC *param0, s32 idx);

BOOL sub_020875AC(UnkStruct_sub_020875AC *param0) {
    switch (param0->unk_64) {
    case 0:
        if (EggHatchParticleSystem_EmittersActive(param0->unk_40) == TRUE) {
            break;
        }

        param0->unk_64++;
        break;
    case 1: {
        s32 shakeProgress = sub_02086E04(param0, 2);

        if (shakeProgress == 1) {
            Sound_PlayEffect(0x714);
            ManagedSprite_SetAnimationFrame(param0->unk_6C, 4);
            EggHatchParticleSystem_CreateEmitter(param0->unk_40, 1);
        }

        if (shakeProgress == 2) {
            param0->unk_60 = 0;
            param0->unk_64++;
        }
    } break;
    default:
        param0->unk_64 = 0;
        param0->unk_60 = 0;
        return FALSE;
    }

    return TRUE;
}
