#include "global.h"

#include "battle/trainer_ai.h"
#include "overlay_10_trainer_ai.h"

void ov10_0221DDCC(BattleSystem *battleSys, BattleContext *ctx) {
    ov10_0221EF24(ctx, 1);
    ctx->trainerAIData.stateFlags = ctx->trainerAIData.stateFlags | 0xb;
}

void ov10_0221DDE8(void) {
}

void ov10_0221DDEC(void) {
}
