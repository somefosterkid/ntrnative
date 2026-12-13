/* ov51_02255294: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sound_playback.h"
#include "sprite.h"
#include "system.h"

#include "../notwin/ov51_02255030.h"

void ov51_02255294(UnkStruct_ov51_02255294 *arg0) {
    u16 temp_r1;
    u16 temp_r2;

    if (gSystem.pressedKeys & 0x200) {
        Sprite_SetAnim(arg0->unk_198, 4U);
        temp_r1 = arg0->unk_278;
        if (temp_r1 != 0) {
            arg0->unk_278 = (u16) (temp_r1 - 1);
            Sound_PlayEffect(0x5E5U);
        }
    } else if ((0x200U >> 1) & gSystem.pressedKeys) {
        Sprite_SetAnim(arg0->unk_19C, 5U);
        temp_r2 = arg0->unk_278;
        if ((s32) temp_r2 < (s32) (arg0->unk_274 - 3)) {
            arg0->unk_278 = (u16) (temp_r2 + 1);
            Sound_PlayEffect(0x5E5U);
        }
    }
}
