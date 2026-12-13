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

void ov12_022380BC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

void ov12_022380CC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

void ov12_022380DC(BattlerSpriteContext *battlerSpriteCtx, int param1, int param2, enum HeapID heapID);

void ov12_022382BC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID)
{
    PokemonSpriteTemplate *v0;
    int v1;
    int v2;
    int v3;
    int v4;
    u32 v5;
    int v6;

    PokemonSprite_Pop(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);

    v0 = PokemonSprite_GetTemplate(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);
    v1 = battlerSpriteCtx->species[battlerSpriteCtx->targetBattler];
    v2 = battlerSpriteCtx->genders[battlerSpriteCtx->targetBattler];
    v4 = battlerSpriteCtx->forms[battlerSpriteCtx->targetBattler];
    v5 = battlerSpriteCtx->personalities[battlerSpriteCtx->targetBattler];

    if (battlerSpriteCtx->types[battlerSpriteCtx->targetBattler] & 0x1) {
        v3 = 2;
    } else {
        v3 = 0;
    }

    CharacterSprite_LoadPokemonSprite(v0->narcID, v0->character, heapID, battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->tiles, v5, FALSE, v3, v0->spindaSpots);

    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->narcID = v0->narcID;
    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->palette = v0->palette;
    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->yOffset = LoadPokemonSpriteYOffset(v1, v2, v3, v4, v5);

    v6 = ov12_022384CC(battlerSpriteCtx->types[battlerSpriteCtx->targetBattler], 1) + battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->yOffset;

    PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_Y_CENTER, v6);
}

void ov12_02238390(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

s16 ov12_022384CC(int battlerType, int coordIndex);
