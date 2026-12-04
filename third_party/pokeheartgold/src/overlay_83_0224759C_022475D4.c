#include "global.h"

#include "battle_castle_app_sprite.h"
#include "sprite.h"

void ov83_022475D4(BattleCastleAppSprite *arg0, s32 arg1);

void ov83_022475D4(BattleCastleAppSprite *arg0, s32 seq) {
    Sprite_SetAnimationFrame(arg0->sprite, 0U);
    Sprite_SetAnimCtrlSeq(arg0->sprite, seq);
}
