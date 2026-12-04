#include "global.h"

#include "frontier/overlay_80_022340E8.h"
#include "overlay_80_battle_arcade.h"

u32 ov80_02234764(BattleArcade *ctx) {
    ctx->currentBattle += 1;
    return (u32)ctx->currentBattle;
}
