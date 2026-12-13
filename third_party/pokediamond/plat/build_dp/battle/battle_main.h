// D/P layout layer (METHOD.md "D/P layout layer"): Platinum battle/battle_main.h with the D/P TrainerIntroData: no recordingType (D/P allocs 0x2c, ov11_0222F988 Heap_Alloc 0x2c / MIi_CpuClearFast 0x2c;
// heapID +0x24, mode +0x28, playerSide +0x29, battleResult/isDone follow).
#ifndef POKEPLATINUM_BATTLE_BATTLE_MAIN_H
#define POKEPLATINUM_BATTLE_BATTLE_MAIN_H

#include <stddef.h>

#include "struct_decls/battle_system.h"

#include "field_battle_data_transfer.h"
#include "overlay_manager.h"
#include "party.h"
#include "string_gf.h"

typedef struct TrainerIntroData {
    FieldBattleDTO *dto;
    Party *party[MAX_BATTLERS];
    String *trainerNames[MAX_BATTLERS];
    enum HeapID heapID;
    u8 mode;
    u8 playerSide;
    u8 battleResult;
    u8 isDone;
} TrainerIntroData;

#ifndef __LP64__
typedef char dp_TrainerIntroData_size[(sizeof(TrainerIntroData) == 0x2C) ? 1 : -1];
typedef char dp_TrainerIntroData_playerSide[(offsetof(TrainerIntroData, playerSide) == 0x29) ? 1 : -1];
#endif

BOOL Battle_Main(ApplicationManager *appMan, int *state);
void BattleSystem_EnterSubMenu(BattleSystem *battleSys);
void BattleSystem_FreeGraphics(BattleSystem *battleSys);
void BattleSystem_ExitSubMenu(BattleSystem *battleSys);
void BattleSystem_HideBattleScreen(BattleSystem *battleSys);
void BattleSystem_SetupBattleScreen(BattleSystem *battleSys);
void BattleSystem_LoadFightOverlay(BattleSystem *battleSys, int flags);

#endif // POKEPLATINUM_BATTLE_BATTLE_MAIN_H
