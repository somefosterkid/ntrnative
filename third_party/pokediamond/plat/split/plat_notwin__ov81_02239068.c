/* TradeSendPhase_RevealSprite: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"
#include "sprite.h"

#include "../notwin/ov81_02238DFC.h"

s32 TradeSendPhase_RevealSprite(UnkStruct_ov81_02239068 *arg0, s32 *arg1) {
    if ((*arg1 == 0) && (IsScreenFadeDone() != 0)) {
        Sprite_SetAnim(arg0->unk_28, 1U);
        Sprite_SetDrawFlag(arg0->unk_28, 1);
        return 1;
    }
    return 0;
}
