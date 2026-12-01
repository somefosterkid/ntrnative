#include "global.h"

// ov12_0225A07C is asm-only on the DS build (asm/overlay_12_battle_controller_opponent_0225A07C.s).
#if defined(SDK_PORT) || defined(NONMATCHING)
#include "constants/heap.h"

#include "battle/battle.h"
#include "battle/battle_message_structs.h"
#include "battle/battle_system.h"
#include "bg_window.h"
#include "heap.h"
#include "overlay_12_battle_controller_opponent.h"
#include "overlay_12_trainer_encounter_data.h"
#include "pokemon.h"
#include "pokepic.h"
#include "sprite_system.h"
#include "sys_task_api.h"

u8 ov12_02261EF0(BattleSystem *battleSys, s32 battler, u8 trainerType);
void ov12_0225CE28(SysTask *task, void *data);
extern const s16 ov07_022377DC[][2];
extern const s16 ov07_022377F4[][3];

// Starts the trainer slide-in: places the encounter terrain sprite, creates the trainer sprite (and a pokepic on the
// player's side in single-like battles) and spawns the ov12_0225CE28 task.
void ov12_0225A07C(BattleSystem *battleSys, OpponentData *opponentData, TrainerEncounterMessage *message) {
    TrainerEncounterData *data;
    UnkBattleSystemSub17C *terrain;
    u32 pos;
    u32 battleType;
    BOOL flag;
    s16 x;
    s16 y;
    PokepicManager *pokepicManager;
    UnkStruct_02070D3C sprite;
    PokepicTemplate tmpl;

    data = Heap_Alloc(HEAP_ID_BATTLE, sizeof(TrainerEncounterData));
    data->state = 0;
    if (opponentData->battlerType & 1) {
        data->face = 2;
        terrain = ov12_0223A8F4(battleSys, 1);
        data->terrain = terrain;
        ManagedSprite_SetPositionXY(terrain->unk0, ov07_022377F4[opponentData->battlerType & 1][0], 0x58);
    } else {
        data->face = 0;
        terrain = ov12_0223A8F4(battleSys, 0);
        data->terrain = terrain;
        ManagedSprite_SetPositionXY(terrain->unk0, ov07_022377F4[opponentData->battlerType & 1][0], 0x88);
    }
    if ((BattleSystem_GetBattleType(battleSys) & 8) || ((BattleSystem_GetBattleType(battleSys) & 0x10) && (opponentData->battlerType & 1))) {
        pos = opponentData->battlerType;
    } else {
        pos = opponentData->battlerType & 1;
    }
    message->trainerType = ov12_02261EF0(battleSys, opponentData->battler, message->trainerType);
    battleType = BattleSystem_GetBattleType(battleSys);
    flag = FALSE;
    if (ov12_0223C140(battleSys, opponentData->battler) != 0xFF) {
        if ((battleType & 2) && !(battleType & 8)) {
            flag = FALSE;
        } else {
            flag = TRUE;
        }
    }
    x = ov07_022377F4[pos][0];
    y = ov07_022377F4[pos][1];
    opponentData->managedSprite = ov12_02261B2C(battleSys, pos, message->trainerType, opponentData->battlerType, flag, x, y);
    data->managedSprite = opponentData->managedSprite;
    if (data->face == 0
        && (BattleSystem_GetBattleType(battleSys) == 0 || BattleSystem_GetBattleType(battleSys) == 0x20
            || BattleSystem_GetBattleType(battleSys) == 0x100 || BattleSystem_GetBattleType(battleSys) == 0x200
            || BattleSystem_GetBattleType(battleSys) == 0x400 || BattleSystem_GetBattleType(battleSys) == 0x1000)) {
        pokepicManager = BattleSystem_GetPokepicManager(battleSys);
        sub_02070D84(message->trainerType, data->face, &sprite);
        tmpl.narcID = sprite.narcId;
        tmpl.charDataID = sprite.ncbr_id;
        tmpl.palDataID = sprite.nclr_id;
        tmpl.species = 0;
        tmpl.isAnimated = 0;
        tmpl.personality = 0;
        data->pokepic = PokepicManager_CreatePokepic(pokepicManager, &tmpl, x, y, ov07_022377F4[pos][2], opponentData->battler, NULL, NULL);
    } else {
        data->pokepic = NULL;
    }
    data->targetX = ov07_022377DC[pos][0];
    data->battleSys = battleSys;
    data->command = message->command;
    data->battler = opponentData->battler;
    data->battlerType = opponentData->battlerType;
    data->enterFrameCount = 0;
    if (data->battlerType == 0 || data->battlerType == 2) {
        BgSetPosTextAndCommit(BattleSystem_GetBgConfig(battleSys), 3, BG_POS_OP_SUB_X, 0x84);
    }
    SysTask_CreateOnMainQueue(ov12_0225CE28, data, 0);
}
#endif
