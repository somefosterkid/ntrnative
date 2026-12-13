/* ov51_02255030: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite.h"
#include "touch_screen.h"

#include "../notwin/ov51_02255030.h"

s32 ov51_02254FE4(Sprite *, s32);

void ov51_02255030(UnkStruct_ov51_02255030 *arg0) {
    arg0->unk_274 = (u16) arg0->unk_270->unk_348;
    if (((u32) arg0->unk_274 > 3U) && ((u32) arg0->unk_276 <= 3U)) {
        arg0->unk_27A = 1U;
        arg0->unk_278 = 0U;
    }
    Sprite_SetDrawFlag(arg0->unk_1A0, (s32) arg0->unk_27A);
    if ((arg0->unk_27A != 0) && (TouchScreen_Touched() == 0)) {
        ov51_02254FE4(arg0->unk_1A0, ((s32) (0x60 * arg0->unk_278) / (s32) (arg0->unk_274 - 3)) + 0x30);
    }
    arg0->unk_276 = (u16) arg0->unk_274;
}
