/* ov11_0224D574: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"
#include "battle/terrain.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/sound.h"
#include "heap.h"
#include "narc.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224D574.h"

PokemonSprite *BattleDisplay_NewPokemonSprite(BattleSystem *battleSys, PokemonSpriteManager *monSpriteMan, PokemonSpriteTemplate *spriteTemplate, int x, int y, int z, int yOffset, int height, int xOffset, int shadowSize, int battler, SpriteAnimFrame *animFrames, PokemonSpriteCallback *callback);
void sub_02069010(SpriteAnimFrame *animFrames, u16 species);
void ov11_0224EEA0(SysTask *task, void *data);
extern const s16 gEncounterCoords[6][3];
extern const s16 gBattlerEncounterX[6][2];

void ov11_0224D574(BattleSystem *battleSys, BattlerData *battlerData, MonEncounterMessage *message)
{
    BOOL isShiny;
    PokemonSpriteTemplate spriteTemplate;
    PokemonSpriteManager *spriteMan = BattleSystem_GetPokemonSpriteManager(battleSys);
    SpriteAnimFrame animFrames[5];
    MonEncounterData *monEncounterData;
    int battleType = BattleSystem_GetBattleType(battleSys);
    u8 yOffset;
    s8 height;
    s8 shadowXOffset;
    u8 shadowSize;

    monEncounterData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(MonEncounterData));

    monEncounterData->state = 0;

    if (battlerData->battlerType & BATTLER_THEM) {
        monEncounterData->face = FACE_FRONT;
        monEncounterData->terrain = BattleSystem_GetTerrainForSide(battleSys, BATTLE_SIDE_ENEMY);
        ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, gEncounterCoords[battlerData->battlerType & BATTLER_THEM][0], 8 * 11);
    } else {
        monEncounterData->face = FACE_BACK;
        monEncounterData->terrain = BattleSystem_GetTerrainForSide(battleSys, BATTLE_SIDE_PLAYER);
        ManagedSprite_SetPositionXY(monEncounterData->terrain->managedSprite, gEncounterCoords[battlerData->battlerType & BATTLER_THEM][0], 128 + 8);
    }

    isShiny = !!message->isShiny;

    BuildPokemonSpriteTemplate(&spriteTemplate, message->species, message->gender, monEncounterData->face, isShiny, message->formNum, message->personality);

    yOffset = LoadPokemonSpriteYOffset(message->species, message->gender, monEncounterData->face, message->formNum, message->personality);

    NARC_ReadFromMemberByIndexPair(&height, NARC_INDEX_POKETOOL__POKEGRA__POKE_YOFS, 0, message->species, 1);
    NARC_ReadFromMemberByIndexPair(&shadowXOffset, NARC_INDEX_POKETOOL__POKEGRA__POKE_SHADOW_OFX, 0, message->species, 1);
    NARC_ReadFromMemberByIndexPair(&shadowSize, NARC_INDEX_POKETOOL__POKEGRA__POKE_SHADOW, 0, message->species, 1);
    sub_02069010(&animFrames[0], message->species);

    monEncounterData->sprite = battlerData->monSprite = BattleDisplay_NewPokemonSprite(battleSys,
        spriteMan,
        &spriteTemplate,
        gEncounterCoords[battlerData->battlerType][0],
        gEncounterCoords[battlerData->battlerType][1],
        gEncounterCoords[battlerData->battlerType][2],
        yOffset,
        height,
        shadowXOffset,
        shadowSize,
        battlerData->battler,
        &animFrames[0],
        NULL);

    if (monEncounterData->face == FACE_FRONT) {
        PokemonSprite_StartFade(monEncounterData->sprite, 8, 8, 0, 0);
    }

    monEncounterData->targetPos = gBattlerEncounterX[battlerData->battlerType][0];
    monEncounterData->battleSys = battleSys;
    monEncounterData->battlerData = battlerData;
    monEncounterData->command = message->command;
    monEncounterData->battler = battlerData->battler;
    monEncounterData->species = message->species;
    monEncounterData->cryMod = message->cryModulation;
    monEncounterData->battlerType = battlerData->battlerType;
    monEncounterData->nature = Pokemon_GetNatureOf(message->personality);
    monEncounterData->isShiny = message->isShiny;

    SysTask_Start(ov11_0224EEA0, monEncounterData, 0);
}
