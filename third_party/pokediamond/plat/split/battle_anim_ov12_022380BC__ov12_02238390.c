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

void ov12_022382BC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

void ov12_02238390(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID)
{
    PokemonSpriteTemplate v0;
    PokemonSpriteTemplate *v1;
    int v2;
    int v3;
    u8 v4;

    PokemonSprite_Push(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);

    v0.narcID = 117;
    v0.palette = 210;
    v0.spindaSpots = 0;
    v0.dummy = 0;
    v0.personality = 0;

    if (battlerSpriteCtx->types[battlerSpriteCtx->targetBattler] & 0x1) {
        v0.character = 209;
        v3 = 135;
    } else {
        v0.character = 208;
        v3 = 134;
    }

    v1 = PokemonSprite_GetTemplate(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);
    *v1 = v0;

    PokemonSprite_ScheduleReloadFromNARC(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);
    CharacterSprite_LoadSpriteFrame0(v1->narcID, v1->character, heapID, battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->tiles);

    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->narcID = v0.narcID;
    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->palette = v0.palette;

    NARC_ReadWholeMemberByIndexPair(&v4, NARC_INDEX_POKETOOL__POKEGRA__HEIGHT_O, v3);
    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->yOffset = v4;
    v2 = ov12_022384CC(battlerSpriteCtx->types[battlerSpriteCtx->targetBattler], 1) + battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->yOffset;

    PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_Y_CENTER, v2);

    if (battlerSpriteCtx->types[battlerSpriteCtx->targetBattler] & 0x1) {
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_SIZE, 1);
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_Y, v2 + (36 - v4));
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_X_OFFSET, 0);
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_Y_OFFSET, 36 - v4);
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_HEIGHT, 0);
    }
}

s16 ov12_022384CC(int battlerType, int coordIndex);
