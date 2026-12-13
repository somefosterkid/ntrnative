/* sub_0208749C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_02086FBC.h"

BOOL sub_0208749C(UnkStruct_sub_0208749C *param0) {
    switch (param0->unk_64) {
    case 0:
        ManagedSprite_SetAnimationFrame(param0->unk_6C, 0);
        param0->unk_64++;
        break;
    case 1:
        param0->unk_60++;

        if (param0->unk_60 >= 25) {
            Sound_PlayEffect(0x714);
            param0->unk_64++;
        }
        break;
    default:
        param0->unk_64 = 0;
        param0->unk_60 = 0;
        return FALSE;
    }

    return TRUE;
}
