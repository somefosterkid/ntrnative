/* BattleDisplay_InitTaskSetTrainerEncounter: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_system.h"
#include "battle/common.h"
#include "battle/message_defs.h"
#include "battle/terrain.h"
#include "bg_window.h"
#include "constants/battle.h"
#include "constants/heap.h"
#include "heap.h"
#include "pokemon.h"
#include "pokemon_sprite.h"
#include "sprite.h"
#include "sprite_system.h"
#include "struct_defs/battle_system.h"
#include "struct_defs/battler_data.h"
#include "struct_defs/sprite_animation_frame.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "../notwin/ov11_0224DB4C.h"

PokemonSprite *BattleDisplay_NewPokemonSprite(BattleSystem *battleSys, PokemonSpriteManager *monSpriteMan, PokemonSpriteTemplate *spriteTemplate, int x, int y, int z, int yOffset, int height, int xOffset, int shadowSize, int battler, SpriteAnimFrame *animFrames, PokemonSpriteCallback *callback);
void sub_02068FE0(PokemonSpriteTemplate *spriteTemplate, u16 trainerType, s32 face, u8 gender);
int sub_0206AA30(u16 trainerType);
void Task_SetTrainerEncounter(SysTask *task, void *data);
extern const s16 gEncounterCoords[6][3];
extern const s16 gBattlerEncounterX[6][2];
ManagedSprite *BattleDisplay_NewManagedSpriteTrainer(BattleSystem *battleSys, int side, int trainerIdx, int battlerType);

void BattleDisplay_InitTaskSetTrainerEncounter(BattleSystem *battleSys, BattlerData *battlerData, TrainerEncounterMessage *message)
{
    PokemonSpriteTemplate spriteTemplate;
    PokemonSpriteManager *monSpriteMan = BattleSystem_GetPokemonSpriteManager(battleSys);
    TrainerEncounterData *trainerEncounterData = Heap_Alloc(HEAP_ID_BATTLE, sizeof(TrainerEncounterData));
    int side;

    trainerEncounterData->state = 0;

    if (battlerData->battlerType & BATTLER_THEM) {
        trainerEncounterData->face = FACE_FRONT;
        trainerEncounterData->terrain = BattleSystem_GetTerrainForSide(battleSys, BATTLE_SIDE_ENEMY);
        ManagedSprite_SetPositionXY(trainerEncounterData->terrain->managedSprite, gEncounterCoords[battlerData->battlerType & BATTLER_THEM][0], 8 * 11);
    } else {
        trainerEncounterData->face = FACE_BACK;
        trainerEncounterData->terrain = BattleSystem_GetTerrainForSide(battleSys, BATTLE_SIDE_PLAYER);
        ManagedSprite_SetPositionXY(trainerEncounterData->terrain->managedSprite, gEncounterCoords[battlerData->battlerType & BATTLER_THEM][0], 128 + 8);
    }

    if ((BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_2vs2)
        || (BattleSystem_GetBattleType(battleSys) & BATTLE_TYPE_TAG && battlerData->battlerType & BATTLE_TYPE_TRAINER)) {
        side = battlerData->battlerType;
    } else {
        side = battlerData->battlerType & BATTLER_THEM;
    }

    sub_02068FE0(&spriteTemplate, message->trainerType, trainerEncounterData->face, BattleSystem_GetTrainerGender(battleSys, battlerData->battler));

    trainerEncounterData->monSprite = battlerData->monSpriteBackup = BattleDisplay_NewPokemonSprite(battleSys,
        monSpriteMan,
        &spriteTemplate,
        gEncounterCoords[side][0],
        gEncounterCoords[side][1],
        gEncounterCoords[side][2],
        0,
        0,
        0,
        0,
        battlerData->battler,
        NULL,
        NULL);

    if (trainerEncounterData->face == FACE_BACK && !(BattleSystem_GetBattleType(battleSys) & (BATTLE_TYPE_SAFARI | BATTLE_TYPE_PAL_PARK))) {
        trainerEncounterData->managedSprite = battlerData->managedSprite = BattleDisplay_NewManagedSpriteTrainer(battleSys,
            side,
            sub_0206AA30(message->trainerType),
            battlerData->battlerType >> 1);
    }

    trainerEncounterData->targetX = gBattlerEncounterX[side][0];
    trainerEncounterData->battleSys = battleSys;
    trainerEncounterData->command = message->command;
    trainerEncounterData->battler = battlerData->battler;
    trainerEncounterData->battlerType = battlerData->battlerType;
    trainerEncounterData->enterFrameCount = 0;

    if (trainerEncounterData->battlerType == BATTLER_TYPE_SOLO_PLAYER
        || trainerEncounterData->battlerType == BATTLER_TYPE_PLAYER_SIDE_SLOT_1) {
        Bg_SetOffset(BattleSystem_GetBgConfig(battleSys), BG_LAYER_MAIN_3, BG_OFFSET_UPDATE_SUB_X, 4 * 33);
    }

    SysTask_Start(Task_SetTrainerEncounter, trainerEncounterData, 0);
}
