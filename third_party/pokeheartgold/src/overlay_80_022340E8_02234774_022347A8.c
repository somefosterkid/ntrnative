#include "global.h"

#include "frontier/overlay_80_022340E8.h"
#include "overlay_80_battle_arcade.h"

u32 ov80_022347A8(BattleArcade *ctx, u32 a1) {
    return (u32)(u16)(ctx->currentBattle + (7 * a1));
}
