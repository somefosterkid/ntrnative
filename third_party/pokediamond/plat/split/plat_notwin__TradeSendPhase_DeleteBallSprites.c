/* TradeSendPhase_DeleteBallSprites: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov81_022393A4.h"
#include "cutscenes/trade_sequence/main.h"
#include "sprite.h"

void TradeSendPhase_DeleteBallSprites(TradeSendPhase *tsPhase)
{
    for (int i = 0; i < 2; i++) {
        if (tsPhase->sprites[i]) {
            Sprite_Delete(tsPhase->sprites[i]);
        }
    }

    SpriteAnimResources_Free(&tsPhase->animResources);
}
