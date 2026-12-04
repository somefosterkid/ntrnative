#include "global.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// asm-only on the DS (asm/overlay_07_0221BEA4_0221C01C.s): typed body for the native port.
#include "bg_window.h"
#include "filesystem.h"
#include "constants/battle.h"
#include "constants/moves.h"
#include "battle/battle_message_structs.h"
#include "overlay_07_battle_anim_battler_context.h"
#include "overlay_07_battle_anim_context.h"
#include "overlay_07_battle_anim_system.h"

void ov07_0221C69C(void);
BOOL ov07_0221C3DC(BattleAnimSystem *system);
void ov07_0221BE44(BattleAnimSystem *system);

typedef struct ov07_02234C64_Array {
    int a[25];
} ov07_02234C64_Array;
extern const ov07_02234C64_Array ov07_02234C64;

BOOL ov07_0221C01C(BattleAnimSystem *system, MoveAnimation *moveAnim, u16 move, BattleAnimBattlerContext *battlerContext) {
    int i;
    int moveID;

    ov07_0221C69C();

    if (ov07_0221C3DC(system) == 0) {
        return FALSE;
    }

    for (i = 0; i < 16; i++) {
        system->cameraProjections[i] = 0;
        system->particleSystemCameraFlip[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        system->scriptVars[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        system->loopStack[i].isActive = FALSE;
        system->loopStack[i].startPos = NULL;
        system->loopStack[i].curIteration = 0;
        system->loopStack[i].maxIterations = 0;
    }

    system->context->command = moveAnim->command;
    system->context->unk_01 = moveAnim->unk_01;
    system->context->move = moveAnim->move;
    system->context->damage = moveAnim->damage;
    system->context->power = moveAnim->power;
    system->context->friendship = moveAnim->friendship;
    system->context->fieldConditions = moveAnim->fieldConditions;
    system->context->effectChance = moveAnim->effectChance;
    system->context->terrain = moveAnim->terrain;
    system->context->attacker = moveAnim->attacker;
    system->context->defender = moveAnim->defender;
    // isTransformed is a flag word: bit 0 isTransformed, bits 1 and 2 are the two unk_0E bits
    system->context->isTransformed = (system->context->isTransformed & ~7) | moveAnim->isTransformed | (moveAnim->unk_0E_2 << 1) | (moveAnim->unk_0E_3 << 2);
    system->context->spriteSystem = battlerContext->spriteSystem;

    GF_ASSERT(battlerContext->spriteSystem != NULL);

    system->bgConfig = battlerContext->bgConfig;
    system->paletteData = battlerContext->paletteData;
    system->context->battleType = battlerContext->battleType;

    for (i = 0; i < 4; i++) {
        system->context->pokemonSpriteData[i] = battlerContext->pokemonSpriteData[i];
        system->context->battlerTypes[i] = battlerContext->battlerTypes[i];
        system->context->battlerSprites[i] = battlerContext->pokemonSprites[i];
        system->context->battlerSpecies[i] = battlerContext->battlerSpecies[i];
        system->context->battlerGenders[i] = battlerContext->battlerGenders[i];
        system->context->battlerShinyFlags[i] = battlerContext->battlerShinyFlags[i];
        system->context->battlerForms[i] = battlerContext->battlerForms[i];
        system->context->battlerPersonalities[i] = battlerContext->battlerPersonalities[i];
        system->context->battlerMoveEffects[i] = battlerContext->battlerMoveEffects[i];
    }

    system->battleBgRefs.narcID = battlerContext->battleBgRef.narcID;
    system->battleBgRefs.tilesNarcMemberIdx = battlerContext->battleBgRef.tilesNarcMemberIdx;
    system->battleBgRefs.paletteNarcMemberIdx = battlerContext->battleBgRef.paletteNarcMemberIdx;
    system->battleBgRefs.tilemapNarcMemberIdx = battlerContext->battleBgRef.tilemapNarcMemberIdx;
    system->battleBgRefs.paletteDestStart = battlerContext->battleBgRef.paletteDestStart;
    system->battleBgRefs.paletteSrcSize = battlerContext->battleBgRef.paletteSrcSize;
    system->context->chatotCry = battlerContext->chatotCry;
    system->context->bgPaletteBuffer = battlerContext->bgPaletteBuffer;
    system->context->bgTiles = battlerContext->bgTiles;

    moveID = move;
    if (moveID == MOVE_SECRET_POWER) {
        ov07_02234C64_Array terrainMoveTable = ov07_02234C64;

        if (system->context->terrain >= TERRAIN_MAX) {
            moveID = MOVE_TRI_ATTACK;
        } else {
            moveID = terrainMoveTable.a[system->context->terrain];
        }
    }
    if (moveID == MOVE_NONE || moveID > NUM_MOVES) {
        moveID = MOVE_POUND;
    }

    system->moveArcID = battlerContext->moveArcID;
    system->scriptData = AllocAndReadWholeNarcMemberByIdPair(system->moveArcID, moveID, system->heapID);
    if (system->scriptData == NULL) {
        GF_ASSERT(system->scriptData != NULL);
        return FALSE;
    }

    system->scriptPtr = system->scriptData;
    system->bgLayerPriorities[0] = GetBgPriority(system->bgConfig, 0);
    system->bgLayerPriorities[1] = GetBgPriority(system->bgConfig, 1);
    system->bgLayerPriorities[2] = GetBgPriority(system->bgConfig, 2);
    system->bgLayerPriorities[3] = GetBgPriority(system->bgConfig, 3);

    for (i = 0; i < 10; i++) {
        system->sprites[i] = NULL;
    }
    for (i = 0; i < 5; i++) {
        system->pokemonSprites[i] = NULL;
        system->usedPokemonSprites[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        system->bgAnim[i] = NULL;
    }
    system->executeAnimScriptFunc = ov07_0221BE44;
    system->scriptDelay = 0;
    system->baseBgPalettes = 0xFF;
    system->moveActive = TRUE;
    return TRUE;
}
#endif
