#include "global.h"
#include "overlay_80_battle_arcade.h"

#include "frontier/overlay_80_02238034.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
s32 ov80_0222A6B8(u8, u16, u16, u16 *, FrontierPokemon *, u8 *, u32 *, u8);
#else
s32 ov80_0222A6B8(u8, u16, u16, u16 *, FrontierPokemon *, u8 *, u32 *, s32);
#endif

s32 ov80_022380A0(u8, u32, u16 *, u8);

extern u8 ov80_0223BE98;

void ov80_02234390(BattleArcade *arg0);

void ov80_02234390(BattleArcade *ctx) {
    u32 v0;
    u32 v3;
    u8 *v4;
    u8 v1;
    u8 v2;

    ov80_022380A0(ctx->challengeType, ov80_02238498(ctx), ctx->trainerIDs, 0xE);
    v1 = ctx->currentBattle;
    v2 = BattleArcade_GetOpponentMonCount(ctx->challengeType, 1);
    ov80_0222A6B8(v2, ctx->trainerIDs[v1], ctx->trainerIDs[v1 + 7], ctx->monSetIDs, ctx->opponentMons, ctx->opponentMonIVs, ctx->opponentMonPersonalities, (s32)(u8)BattleArcade_MultiplayerCheck((s32)ctx->challengeType));
    v0 = ov80_02238498(ctx);
    v4 = &ov80_0223BE98;
    v3 = 0;
loop_1:
    if ((s32)v0 >= (s32)*v4) {
        ctx->rouletteSpeed = *(u8 *)(&ov80_0223BE98 + 1 + (v3 * 2));
        return;
    }
    v3 += 1;
    v4 += 2;
    if (v3 >= 3U) {
        return;
    }
    goto loop_1;
}
