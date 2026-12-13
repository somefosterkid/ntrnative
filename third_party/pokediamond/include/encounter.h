#ifndef POKEDIAMOND_ENCOUNTER_H
#define POKEDIAMOND_ENCOUNTER_H

#include "battle_setup.h"
#include "field_system.h"
#include "party.h"
#include "task.h"

typedef struct Encounter {
    u32 *winFlag;
    s32 effect;
    s32 bgm;
    s32 unkC;
    BattleSetup *setup;
} Encounter;

typedef struct WildEncounter {
    s32 state;
    s32 effect;
    s32 bgm;
    u32 *winFlag;
    BattleSetup *setup;
} WildEncounter;

struct BattleTower;

void sub_02046948(FieldTask *taskManager, struct BattleTower *param1, u32 *winFlag);
void sub_020469B8(FieldSystem *fieldSystem, BattleSetup *setup);
void sub_02046A20(FieldSystem *fieldSystem, FieldTask *taskManager, BattleSetup *setup);
void SetupAndStartHoneyTreeBattle(FieldTask *taskManager, u32 *winFlag);
void SetupAndStartWildBattle(FieldTask *taskManager, u16 species, u8 level, u32 *winFlag, BOOL canFlee);
void Encounter_NewVsPalParkTransfer(FieldSystem *fieldSystem, BattleSetup *setup);
void SetupAndStartFirstBattle(FieldTask *taskManager, u16 species, u8 level);
void SetupAndStartTutorialBattle(FieldTask *taskManager);
void SetupAndStartTrainerBattle(FieldTask *taskManager, u32 opponentTrainer1, u32 opponentTrainer2, u32 followerTrainerNum, enum HeapID heapID, u32 *winFlag);
void sub_02047174(FieldTask *taskManager, void *param1, u32 battleType);
void sub_020471C0(FieldTask *taskManager, s32 target, s32 maxLevel, u32 flag);
void Encounter_NewVsLinkWithRecording(FieldSystem *fieldSystem, void *param1, s32 battleType);
void Encounter_NewVsLinkWithRecordingAndParty(FieldSystem *fieldSystem, Party *party, s32 battleType);

#endif // POKEDIAMOND_ENCOUNTER_H
