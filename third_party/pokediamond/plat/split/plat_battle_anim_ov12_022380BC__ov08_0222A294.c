#include "battle_anim/ov12_022380BC.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/const_ov12_0223B0A0.h"
#include "battle_anim/struct_ov12_022380DC.h"

#include "character_sprite.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"

void ov12_022380DC(BattlerSpriteContext *battlerSpriteCtx, int param1, int param2, enum HeapID heapID);

extern const s16 gEncounterCoords[6][3];

extern const s16 gBattlerEncounterX[6][2];

extern const s16 gSlideTrainerInCoords[6][3];

void ov12_022380BC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID)
{
    ov12_022380DC(battlerSpriteCtx, battlerSpriteCtx->targetBattler, 0, heapID);
}

void ov12_022380CC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID)
{
    ov12_022380DC(battlerSpriteCtx, battlerSpriteCtx->sourceBattler, 1, heapID);
}

void ov12_022380DC(BattlerSpriteContext *battlerSpriteCtx, int param1, int param2, enum HeapID heapID);

void ov12_022382BC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

void ov12_02238390(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

s16 ov12_022384CC(int battlerType, int coordIndex);
