/* sub_020874E4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "cutscenes/egg_hatch/graphics.h"
#include "inlines.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_020874E4.h"

s32 sub_02086E04(UnkStruct_sub_020874E4 *param0, s32 idx);

BOOL sub_020874E4(UnkStruct_sub_020874E4 *param0) {
    switch (param0->unk_64) {
    case 0:
        if (EggHatchParticleSystem_EmittersActive(param0->unk_40) == TRUE) {
            break;
        }

        ManagedSprite_SetAnimationFrame(param0->unk_6C, 1);
        param0->unk_64++;
        break;
    case 1:
        if (sub_02086E04(param0, 0) == 2) {
            Sound_PlayEffect(0x714);
            ManagedSprite_SetAnimationFrame(param0->unk_6C, 2);
            param0->unk_64++;
            param0->unk_60 = 0;
        }
        break;
    default:
        if (sub_02086E04(param0, 0) == 2) {
            ManagedSprite_SetAnimationFrame(param0->unk_6C, 2);
            param0->unk_64 = 0;
            param0->unk_60 = 0;
            return FALSE;
        }
        break;
    }

    return TRUE;
}
