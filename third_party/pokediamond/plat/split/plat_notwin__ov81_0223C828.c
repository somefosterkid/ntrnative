/* TradeReceivePhase_Animate: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "screen_fade.h"
#include "sprite.h"

#include "../notwin/ov81_0223C60C.h"

s32 TradeReceivePhase_Animate(UnkStruct_ov81_0223C828 *arg0, s32 *arg1) {
    if ((*arg1 == 0) && (IsScreenFadeDone() != 0)) {
        Sprite_SetAnim(arg0->unk_2C, 1U);
        Sprite_SetDrawFlag(arg0->unk_2C, 1);
        return 1;
    }
    return 0;
}
