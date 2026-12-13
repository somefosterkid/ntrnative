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

void ov12_022380DC(BattlerSpriteContext *battlerSpriteCtx, int param1, int param2, enum HeapID heapID)
{
    PokemonSpriteTemplate v0;
    PokemonSpriteTemplate *v1;
    int v2;
    int v3;
    int v4;
    int v5;
    int v6;
    u32 v7;
    int v8;
    s8 v9;
    s8 v10;
    s8 v11;
    u8 v12;

    PokemonSprite_Push(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);

    v2 = battlerSpriteCtx->species[battlerSpriteCtx->sourceBattler];
    v3 = battlerSpriteCtx->genders[battlerSpriteCtx->sourceBattler];
    v5 = battlerSpriteCtx->shinyFlags[battlerSpriteCtx->sourceBattler];
    v6 = battlerSpriteCtx->forms[battlerSpriteCtx->sourceBattler];
    v7 = battlerSpriteCtx->personalities[battlerSpriteCtx->sourceBattler];

    if (param2) {
        if (battlerSpriteCtx->types[param1] & 0x1) {
            v4 = 0;
        } else {
            v4 = 2;
        }
    } else {
        if (battlerSpriteCtx->types[param1] & 0x1) {
            v4 = 2;
        } else {
            v4 = 0;
        }
    }

    BuildPokemonSpriteTemplate(&v0, v2, v3, v4, v5, v6, v7);

    v1 = PokemonSprite_GetTemplate(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);
    *v1 = v0;

    PokemonSprite_ScheduleReloadFromNARC(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler]);
    CharacterSprite_LoadPokemonSprite(v1->narcID, v1->character, heapID, battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->tiles, v7, FALSE, v4, v1->spindaSpots);

    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->narcID = v1->narcID;
    battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->palette = v1->palette;

    v11 = battlerSpriteCtx->pokemonSpriteData[battlerSpriteCtx->targetBattler]->yOffset = LoadPokemonSpriteYOffset(v2, v3, v4, v6, v7);
    v8 = ov12_022384CC(battlerSpriteCtx->types[battlerSpriteCtx->targetBattler], 1);

    PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_Y_CENTER, v8 + v11);

    if (v4 == 2) {
        NARC_ReadFromMemberByIndexPair(&v9, NARC_INDEX_POKETOOL__POKEGRA__POKE_YOFS, 0, v2, 1);
        NARC_ReadFromMemberByIndexPair(&v10, NARC_INDEX_POKETOOL__POKEGRA__POKE_SHADOW_OFX, 0, v2, 1);
        NARC_ReadFromMemberByIndexPair(&v12, NARC_INDEX_POKETOOL__POKEGRA__POKE_SHADOW, 0, v2, 1);

        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_SIZE, v12);
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_Y, (v8 + v11) + (36 - v11));
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_X_OFFSET, v10);
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_Y_OFFSET, 36 - v11);
        PokemonSprite_SetAttribute(battlerSpriteCtx->sprites[battlerSpriteCtx->targetBattler], MON_SPRITE_SHADOW_HEIGHT, v9);
    }
}

void ov12_022382BC(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

void ov12_02238390(BattlerSpriteContext *battlerSpriteCtx, enum HeapID heapID);

s16 ov12_022384CC(int battlerType, int coordIndex);
