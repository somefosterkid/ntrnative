#include "encounter.h"

#include "global.h"

#include "constants/battle.h"
#include "constants/game_stats.h"

#include "blackout.h"
#include "field_system.h"
#include "igt.h"
#include "map_object.h"
#include "save_vars_flags.h"
#include "task.h"
#include "unk_020040F4.h"
#include "unk_02022504.h"
#include "unk_02029FB0.h"
#include "unk_0204AEA8.h"
#include "unk_0204AF24.h"
#include "unk_0205EC84.h"
#include "unk_0205FA2C.h"
#include "use_item_on_mon.h"

extern void sub_0203780C(FieldSystem *fieldSystem, BattleSetup *battleSetup);
extern void BattleSetup_Delete(BattleSetup *setup);
extern BOOL IsBattleResultWin(u32 winFlag);
extern void FieldBattleDTO_UpdateFieldSystem(BattleSetup *setup, FieldSystem *fieldSystem);
extern void TVSegment_Save_CatchThatPokemonShow(FieldSystem *fieldSystem, struct CaptureAttempt *param1, u32 winFlag);
extern void sub_0202E25C(SaveData *saveData, s32 param1);
extern void FieldBattleDTO_UpdatePokedex(BattleSetup *setup, FieldSystem *fieldSystem);
extern BattleSetup *BattleTower_SetupBattle(struct BattleTower *param0, FieldSystem *fieldSystem);
extern s32 EncEffects_CutInEffect(BattleSetup *battleSetup);
extern s32 EncEffects_BGM(BattleSetup *battleSetup);
extern void RadarChain_Clear(struct RadarChain *param0);
extern u32 GetRadarChainActive(struct RadarChain *param0);
extern void SetupGrassPatches(FieldSystem *fieldSystem, u32 winFlag, struct RadarChain *param2);
extern void FieldSystem_CreateShakingRadarPatches(FieldSystem *fieldSystem, struct RadarChain *param1);
extern BOOL sub_0205DF9C(struct RadarChain *param0);
extern u32 sub_0205E0A4(struct RadarChain *param0);
extern void RoamerAfterBattle_UpdateRoamers(FieldSystem *fieldSystem, BattleSetup *setup);
extern void TVBroadcast_UpdateSafariGameData(SafariZone *safariZone, Pokemon *pokemon);
extern LocalFieldData *Save_LocalFieldData_Get(SaveData *save);
extern u16 *LocalFieldData_GetSafariBallsCounter(LocalFieldData *localFieldData);
extern Location *LocalFieldData_GetDynamicWarp(LocalFieldData *localFieldData);
extern void FieldTask_ChangeMapByLocation(FieldTask *taskManager, Location *location);
extern void QueueScript(FieldTask *taskManager, u16 script, LocalMapObject *lastInteracted, void *param3);
extern BattleSetup *BattleSetup_New(enum HeapID heapID, u32 flags);
extern void FieldBattleDTO_Init(BattleSetup *setup, FieldSystem *fieldSystem);
extern void CreateWildMon_HoneyTree(FieldSystem *fieldSystem, BattleSetup *setup);
extern void CreateWildMon_Scripted(FieldSystem *fieldSystem, u16 species, u8 level, BattleSetup *setup);
extern void PalPark_HandleBattleEnd(FieldSystem *fieldSystem, BattleSetup *setup);
extern u32 PalPark_CountMonsNotCaught(FieldSystem *fieldSystem);
extern void StartScriptFromMenu(FieldTask *taskManager, u16 script, LocalMapObject *lastInteracted);
extern BattleSetup *FieldBattleDTO_NewCatchingTutorial(enum HeapID heapID, FieldSystem *fieldSystem);
extern void FieldBattleDTO_InitWithPartyOrderFromSave(BattleSetup *setup, FieldSystem *fieldSystem, void *param2);
extern void FieldBattleDTO_InitWithNormalizedMonLevels(BattleSetup *setup, FieldSystem *fieldSystem, s32 maxLevel);
extern void FieldCommManager_EnterBattleRoom(FieldSystem *fieldSystem);
extern void FieldBattleDTO_InitWithPartyOrder(BattleSetup *setup, FieldSystem *fieldSystem, Party *party, void *param3);
extern void *JournalEntry_CreateEventMonDefeated(IGT *igt, u16 species, u8 gender, u8 param3, enum HeapID heapID);
extern void *JournalEntry_CreateEventMonCaught(IGT *igt, u16 species, u8 gender, u8 param3, enum HeapID heapID);
extern void JournalEntry_SaveData(struct JournalEntry *param0, void *param1, u32 param2);
extern void JournalEntry_CreateAndSaveEventTrainer(struct JournalEntry *param0, u16 mapId, u16 trainerId, enum HeapID heapID);

static BOOL Task_StartBattle(FieldTask *taskManager);
static void CallTask_StartBattle(FieldTask *taskManager, BattleSetup *setup);
static Encounter *Encounter_New(BattleSetup *setup, s32 effect, s32 bgm, u32 *winFlag);
static void Encounter_Delete(Encounter *encounter);
static BOOL Encounter_GetResult(Encounter *encounter);
static void sub_020465E4(BattleSetup *setup, FieldSystem *fieldSystem);
static BOOL Task_StartEncounter(FieldTask *taskManager);
static void CallTask_StartEncounter(FieldTask *taskManager, BattleSetup *setup, s32 effect, s32 bgm, u32 *winFlag);
static void sub_0204671C(s32 flag, FieldSystem *fieldSystem);
static BOOL Task_02046758(FieldTask *taskManager);
static BOOL Task_020467FC(FieldTask *taskManager);
static BOOL Task_02046878(FieldTask *taskManager);
static void CallTask_02046878(FieldTask *taskManager, BattleSetup *battleSetup, s32 effect, s32 bgm, u32 *winFlag);
static WildEncounter *WildEncounter_New(BattleSetup *setup, s32 effect, s32 bgm, u32 *winFlag);
static void WildEncounter_Delete(WildEncounter *encounter);
static BOOL Task_WildEncounter(FieldTask *taskManager);
static BOOL Task_SafariEncounter(FieldTask *taskManager);
static BOOL Task_PalParkEncounter(FieldTask *taskManager);
static BOOL Task_TutorialBattle(FieldTask *taskManager);
static BOOL sub_02047220(FieldTask *taskManager);
static void sub_020472F4(FieldSystem *fieldSystem, BattleSetup *setup);
static void sub_020473CC(FieldSystem *fieldSystem, BattleSetup *setup);

static BOOL Task_StartBattle(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    BattleSetup *battleSetup = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        sub_0203780C(fieldSystem, battleSetup);
        (*state)++;
        break;
    case 1:
        if (!FieldSystem_ApplicationIsRunning(fieldSystem)) {
            return TRUE;
        }
        break;
    }

    return FALSE;
}

static void CallTask_StartBattle(FieldTask *taskManager, BattleSetup *setup) {
    TaskManager_Call(taskManager, Task_StartBattle, setup);
}

static Encounter *Encounter_New(BattleSetup *setup, s32 effect, s32 bgm, u32 *winFlag) {
    Encounter *encounter = Heap_AllocAtEnd(HEAP_ID_FIELD, sizeof(Encounter));
    encounter->winFlag = winFlag;
    if (winFlag != NULL) {
        *winFlag = BATTLE_OUTCOME_NONE;
    }
    encounter->effect = effect;
    encounter->bgm = bgm;
    encounter->setup = setup;
    return encounter;
}

static void Encounter_Delete(Encounter *encounter) {
    BattleSetup_Delete(encounter->setup);
    Heap_Free(encounter);
}

static BOOL Encounter_GetResult(Encounter *encounter) {
    if (encounter->winFlag != NULL) {
        *(encounter->winFlag) = encounter->setup->winFlag;
    }
    return IsBattleResultWin(encounter->setup->winFlag);
}

static void sub_020465E4(BattleSetup *setup, FieldSystem *fieldSystem) {
    if (!(setup->flags & BATTLE_TYPE_DEBUG)) {
        FieldBattleDTO_UpdateFieldSystem(setup, fieldSystem);
    }
}

static BOOL Task_StartEncounter(FieldTask *taskManager) { // todo: better name
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        MapObjectManager_PauseAllMovement(fieldSystem->mapObjMan);
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        (*state)++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 3:
        sub_020465E4(encounter->setup, fieldSystem);
        if (encounter->setup->flags == BATTLE_TYPE_NONE || encounter->setup->flags == BATTLE_TYPE_8 || encounter->setup->flags == (BATTLE_TYPE_DOUBLES | BATTLE_TYPE_MULTI | BATTLE_TYPE_6)) {
            TVSegment_Save_CatchThatPokemonShow(fieldSystem, encounter->setup->unk134, encounter->setup->winFlag);
        }

        if (Encounter_GetResult(encounter) == FALSE) {
            Encounter_Delete(encounter);
            return TRUE;
        }

        if (Save_VarsFlags_CheckHaveFollower(Save_VarsFlags_Get(fieldSystem->saveData))) {
            HealParty(SaveArray_Party_Get(fieldSystem->saveData));
        }

        sub_020472F4(fieldSystem, encounter->setup);
        sub_020473CC(fieldSystem, encounter->setup);
        CallTask_RestoreOverworld(taskManager);
        (*state)++;
        break;
    case 4:
        MapObjectManager_UnpauseAllMovement(fieldSystem->mapObjMan);
        CallTask_FadeFromBlack(taskManager);
        (*state)++;
        break;
    case 5:
        Encounter_Delete(encounter);
        return TRUE;
        break;
    }

    return FALSE;
}

static void CallTask_StartEncounter(FieldTask *taskManager, BattleSetup *setup, s32 effect, s32 bgm, u32 *winFlag) {
    Encounter *encounter = Encounter_New(setup, effect, bgm, winFlag);
    TaskManager_Call(taskManager, Task_StartEncounter, encounter);
}

static void sub_0204671C(s32 flag, FieldSystem *fieldSystem) {
    switch (flag & 0xF) {
    case 1:
    case 6:
        sub_0202E25C(fieldSystem->saveData, 1);
        break;
    case 2:
    case 5:
        sub_0202E25C(fieldSystem->saveData, -1);
        break;
    }
}

static BOOL Task_02046758(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);
    switch (*state) {
    case 0:
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        (*state)++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 3:
        sub_0204671C(encounter->setup->winFlag, fieldSystem);
        FieldBattleDTO_UpdatePokedex(encounter->setup, fieldSystem);
        GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK21);
        CallTask_RestoreOverworld(taskManager);
        (*state)++;
        break;
    case 4:
    case 5: //??
        Encounter_Delete(encounter);
        return TRUE;
    }
    return FALSE;
}

static BOOL Task_020467FC(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        Sound_SetSceneAndPlayBGM(5, encounter->bgm, 1);
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 1:
        sub_0204671C(encounter->setup->winFlag, fieldSystem);
        FieldBattleDTO_UpdatePokedex(encounter->setup, fieldSystem);
        GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK21);
        (*state)++;
        break;
    case 2:
        Encounter_Delete(encounter);
        return TRUE;
    }
    return FALSE;
}

static BOOL Task_02046878(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        (*state)++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 3:
        FieldBattleDTO_UpdatePokedex(encounter->setup, fieldSystem);
        sub_02060044(fieldSystem, &encounter->setup->unk138);
        Encounter_GetResult(encounter);
        CallTask_RestoreOverworld(taskManager);
        (*state)++;
        break;
    case 4:
        CallTask_FadeFromBlack(taskManager);
        (*state)++;
        break;
    case 5:
        Encounter_Delete(encounter);
        return TRUE;
    }
    return FALSE;
}

static void CallTask_02046878(FieldTask *taskManager, BattleSetup *battleSetup, s32 effect, s32 bgm, u32 *winFlag) { // CallTask_02046878
    Encounter *encounter = Encounter_New(battleSetup, effect, bgm, winFlag);
    TaskManager_Call(taskManager, Task_02046878, encounter);
}

void sub_02046948(FieldTask *taskManager, struct BattleTower *param1, u32 *winFlag) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    BattleSetup *battleSetup = BattleTower_SetupBattle(param1, fieldSystem);
    s32 effect = EncEffects_CutInEffect(battleSetup);
    s32 bgm = EncEffects_BGM(battleSetup);
    CallTask_02046878(taskManager, battleSetup, effect, bgm, winFlag);
}

static WildEncounter *WildEncounter_New(BattleSetup *setup, s32 effect, s32 bgm, u32 *winFlag) {
    WildEncounter *encounter = Heap_AllocAtEnd(HEAP_ID_FIELD, sizeof(WildEncounter));
    encounter->winFlag = winFlag;
    if (winFlag != NULL) {
        *winFlag = BATTLE_OUTCOME_NONE;
    }
    encounter->effect = effect;
    encounter->bgm = bgm;
    encounter->setup = setup;
    encounter->state = 0;
    return encounter;
}

static void WildEncounter_Delete(WildEncounter *encounter) {
    BattleSetup_Delete(encounter->setup);
    Heap_Free(encounter);
}

void sub_020469B8(FieldSystem *fieldSystem, BattleSetup *setup) {
    SaveVarsFlags *flags = Save_VarsFlags_Get(fieldSystem->saveData);

    if (Save_VarsFlags_CheckSafariSysFlag(flags)) {
        Encounter *encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
        FieldSystem_CreateTask(fieldSystem, Task_SafariEncounter, encounter);
    } else {
        WildEncounter *encounter = WildEncounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
        FieldSystem_CreateTask(fieldSystem, Task_WildEncounter, encounter);
    }
}

void sub_02046A20(FieldSystem *fieldSystem, FieldTask *taskManager, BattleSetup *setup) {
    SaveVarsFlags *flags = Save_VarsFlags_Get(fieldSystem->saveData);

    if (Save_VarsFlags_CheckSafariSysFlag(flags)) {
        Encounter *encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
        TaskManager_Jump(taskManager, Task_SafariEncounter, encounter);
    } else {
        WildEncounter *encounter = WildEncounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
        TaskManager_Jump(taskManager, Task_WildEncounter, encounter);
    }
}

static BOOL Task_WildEncounter(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    WildEncounter *encounter = TaskManager_GetEnvironment(taskManager);

    switch (encounter->state) {
    case 0:
        MapObjectManager_PauseAllMovement(fieldSystem->mapObjMan);
        GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK7);
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        encounter->state++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        encounter->state++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        encounter->state++;
        break;
    case 3:
        sub_020465E4(encounter->setup, fieldSystem);
        TVSegment_Save_CatchThatPokemonShow(fieldSystem, encounter->setup->unk134, encounter->setup->winFlag);

        if (IsBattleResultWin(encounter->setup->winFlag) == FALSE) {
            WildEncounter_Delete(encounter);
            RadarChain_Clear(fieldSystem->chain);
            TaskManager_Jump(taskManager, Task_Blackout, NULL);
            return FALSE;
        }

        if (Save_VarsFlags_CheckHaveFollower(Save_VarsFlags_Get(fieldSystem->saveData))) {
            HealParty(SaveArray_Party_Get(fieldSystem->saveData));
        }

        sub_020472F4(fieldSystem, encounter->setup);
        sub_020473CC(fieldSystem, encounter->setup);

        if (GetRadarChainActive(fieldSystem->chain) != 0) {
            if (sub_0205E0A4(fieldSystem->chain) != 0) {
                if (encounter->setup->winFlag != BATTLE_OUTCOME_WIN && encounter->setup->winFlag != BATTLE_OUTCOME_MON_CAUGHT) {
                    RadarChain_Clear(fieldSystem->chain);
                }
            } else {
                RadarChain_Clear(fieldSystem->chain);
            }
        }
        CallTask_RestoreOverworld(taskManager);
        encounter->state++;
        break;
    case 4:
        RoamerAfterBattle_UpdateRoamers(fieldSystem, encounter->setup);
        CallTask_FadeFromBlack(taskManager);
        encounter->state++;
        break;
    case 5:
        if (GetRadarChainActive(fieldSystem->chain) != 0) {
            SetupGrassPatches(fieldSystem, encounter->setup->winFlag, fieldSystem->chain);
            FieldSystem_CreateShakingRadarPatches(fieldSystem, fieldSystem->chain);
        }
        encounter->state++;
        break;
    case 6:
        if (sub_0205DF9C(fieldSystem->chain)) {
            MapObjectManager_UnpauseAllMovement(fieldSystem->mapObjMan);
            WildEncounter_Delete(encounter);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static BOOL Task_SafariEncounter(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);
    u16 *safariBalls = LocalFieldData_GetSafariBallsCounter(Save_LocalFieldData_Get(fieldSystem->saveData));

    switch (*state) {
    case 0:
        MapObjectManager_PauseAllMovement(fieldSystem->mapObjMan);
        GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK7);
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        (*state)++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 3:
        sub_020465E4(encounter->setup, fieldSystem);
        if (encounter->setup->winFlag == BATTLE_OUTCOME_MON_CAUGHT) {
            SafariZone *safariZone = Save_SafariZone_Get(fieldSystem->saveData);
            Pokemon *pokemon = Party_GetMonByIndex(encounter->setup->party[BATTLER_ENEMY], 0);
            TVBroadcast_UpdateSafariGameData(safariZone, pokemon);
        }

        sub_020472F4(fieldSystem, encounter->setup);

        if (*safariBalls == 0 && encounter->setup->winFlag != BATTLE_OUTCOME_MON_CAUGHT) {
            Location *location = LocalFieldData_GetDynamicWarp(Save_LocalFieldData_Get(fieldSystem->saveData));
            FieldTask_ChangeMapByLocation(taskManager, location);
        }
        sub_020473CC(fieldSystem, encounter->setup);
        (*state)++;
        break;
    case 4:
        CallTask_RestoreOverworld(taskManager);
        (*state)++;
        break;
    case 5:
        MapObjectManager_UnpauseAllMovement(fieldSystem->mapObjMan);
        CallTask_FadeFromBlack(taskManager);
        (*state)++;
        break;
    case 6:
        if (*safariBalls == 0) {
            if (encounter->setup->winFlag == BATTLE_OUTCOME_MON_CAUGHT) {
                QueueScript(taskManager, 0x2262, NULL, NULL);
            } else {
                QueueScript(taskManager, 0x2269, NULL, NULL);
            }
        } else {
            PCStorage *pc = SaveArray_PCStorage_Get(fieldSystem->saveData);
            Party *party = SaveArray_Party_Get(fieldSystem->saveData);
            if (PCStorage_FindFirstBoxWithEmptySlot(pc) == NUM_BOXES && Party_GetCount(party) == PARTY_SIZE) {
                QueueScript(taskManager, 0x2276, NULL, NULL);
            }
        }
        (*state)++;
        break;
    case 7:
        Encounter_Delete(encounter);
        return TRUE;
    }
    return FALSE;
}

void SetupAndStartHoneyTreeBattle(FieldTask *taskManager, u32 *winFlag) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    RadarChain_Clear(fieldSystem->chain);
    BattleSetup *setup = BattleSetup_New(HEAP_ID_FIELD, BATTLE_TYPE_NONE);
    FieldBattleDTO_Init(setup, fieldSystem);

    setup->unk150 = 0;
    setup->unk154 = 0;
    CreateWildMon_HoneyTree(fieldSystem, setup);

    GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK7);

    CallTask_StartEncounter(taskManager, setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), winFlag);
}

void SetupAndStartWildBattle(FieldTask *taskManager, u16 species, u8 level, u32 *winFlag, BOOL canFlee) {
    BattleSetup *setup;
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    RadarChain_Clear(fieldSystem->chain);
    setup = BattleSetup_New(HEAP_ID_FIELD, BATTLE_TYPE_NONE);
    FieldBattleDTO_Init(setup, fieldSystem);
    CreateWildMon_Scripted(fieldSystem, species, level, setup);

    if (canFlee) {
        setup->unk18C |= 8;
    }

    GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK7);

    CallTask_StartEncounter(taskManager, setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), winFlag);
}

static BOOL Task_PalParkEncounter(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        MapObjectManager_PauseAllMovement(fieldSystem->mapObjMan);
        GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK7);
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        (*state)++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 3:
        sub_020465E4(encounter->setup, fieldSystem);
        PalPark_HandleBattleEnd(fieldSystem, encounter->setup);
        sub_020472F4(fieldSystem, encounter->setup);
        (*state)++;
        break;
    case 4:
        CallTask_RestoreOverworld(taskManager);
        (*state)++;
        break;
    case 5:
        MapObjectManager_UnpauseAllMovement(fieldSystem->mapObjMan);
        CallTask_FadeFromBlack(taskManager);
        (*state)++;
        break;
    case 6:
        Encounter_Delete(encounter);
        if (PalPark_CountMonsNotCaught(fieldSystem) == 0) {
            StartScriptFromMenu(taskManager, 3, NULL);
            return FALSE;
        }
        return TRUE;
    }

    return FALSE;
}

void Encounter_NewVsPalParkTransfer(FieldSystem *fieldSystem, BattleSetup *setup) {
    Encounter *encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
    FieldSystem_CreateTask(fieldSystem, Task_PalParkEncounter, encounter);
}

void SetupAndStartFirstBattle(FieldTask *taskManager, u16 species, u8 level) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    BattleSetup *setup = BattleSetup_New(HEAP_ID_FIELD, BATTLE_TYPE_NONE);
    FieldBattleDTO_Init(setup, fieldSystem);

    CreateWildMon_Scripted(fieldSystem, species, level, setup);

    setup->unk18C = 1;

    GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK7);

    CallTask_StartEncounter(taskManager, setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
}

static BOOL Task_TutorialBattle(FieldTask *taskManager) {
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        MapObjectManager_PauseAllMovement(fieldSystem->mapObjMan);
        sub_0204AEF8(taskManager, encounter->effect, encounter->bgm);
        (*state)++;
        break;
    case 1:
        FieldTransition_FinishMap(taskManager);
        (*state)++;
        break;
    case 2:
        CallTask_StartBattle(taskManager, encounter->setup);
        (*state)++;
        break;
    case 3:
        (*state)++;
        break;
    case 4:
        CallTask_RestoreOverworld(taskManager);
        (*state)++;
        break;
    case 5:
        MapObjectManager_UnpauseAllMovement(fieldSystem->mapObjMan);
        CallTask_FadeFromBlack(taskManager);
        (*state)++;
        break;
    case 6:
        Encounter_Delete(encounter);
        return TRUE;
    }
    return FALSE;
}

void SetupAndStartTutorialBattle(FieldTask *taskManager) {
    Encounter *encounter;
    BattleSetup *setup;
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);

    setup = FieldBattleDTO_NewCatchingTutorial(HEAP_ID_FIELD, fieldSystem);
    encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);

    TaskManager_Call(taskManager, Task_TutorialBattle, encounter);
}

void SetupAndStartTrainerBattle(FieldTask *taskManager, u32 opponentTrainer1, u32 opponentTrainer2, u32 followerTrainerNum, enum HeapID heapID, u32 *winFlag) {
    u32 battleType;
    BattleSetup *setup;
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);

    if (opponentTrainer2 != 0 && opponentTrainer1 != opponentTrainer2) {
        if (followerTrainerNum == 0) {
            battleType = (BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_INGAME_PARTNER);
        } else {
            battleType = (BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_MULTI | BATTLE_TYPE_6);
        }
    } else if (opponentTrainer1 == opponentTrainer2) {
        battleType = (BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLES);
    } else {
        battleType = BATTLE_TYPE_TRAINER;
    }
    RadarChain_Clear(fieldSystem->chain);

    setup = BattleSetup_New(HEAP_ID_FIELD, battleType);
    FieldBattleDTO_Init(setup, fieldSystem);

    setup->trainerId[BATTLER_ENEMY] = opponentTrainer1;
    setup->trainerId[BATTLER_ENEMY2] = opponentTrainer2;
    setup->trainerId[BATTLER_PLAYER2] = followerTrainerNum;

    EnemyTrainerSet_Init(setup, fieldSystem->saveData, heapID);

    GameStats_Inc(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK8);

    CallTask_StartEncounter(taskManager, setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), winFlag);
}

void sub_02047174(FieldTask *taskManager, void *param1, u32 battleType) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter;
    BattleSetup *setup;

    setup = BattleSetup_New(HEAP_ID_FIELD, battleType);

    FieldBattleDTO_InitWithPartyOrderFromSave(setup, fieldSystem, param1);

    encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);

    TaskManager_Call(taskManager, Task_02046758, encounter);
}

void sub_020471C0(FieldTask *taskManager, s32 target, s32 maxLevel, u32 flag) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter;
    BattleSetup *setup;

    if (flag != 0) {
        setup = BattleSetup_New(HEAP_ID_FIELD, BATTLE_TYPE_LINK | BATTLE_TYPE_TRAINER);
    } else {
        setup = BattleSetup_New(HEAP_ID_FIELD, BATTLE_TYPE_LINK | BATTLE_TYPE_DOUBLES | BATTLE_TYPE_TRAINER);
    }

    FieldBattleDTO_InitWithNormalizedMonLevels(setup, fieldSystem, maxLevel);

    encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);
    encounter->unkC = target;

    TaskManager_Call(taskManager, Task_020467FC, encounter);
}

static BOOL sub_02047220(FieldTask *taskManager) {
    FieldSystem *fieldSystem = TaskManager_GetFieldSystem(taskManager);
    Encounter *encounter = TaskManager_GetEnvironment(taskManager);
    u32 *state = TaskManager_GetStatePtr(taskManager);

    switch (*state) {
    case 0:
        TaskManager_Call(taskManager, Task_02046758, encounter);
        (*state)++;
        break;
    case 1:
        FieldCommManager_EnterBattleRoom(fieldSystem);
        return TRUE;
    }
    return FALSE;
}

void Encounter_NewVsLinkWithRecording(FieldSystem *fieldSystem, void *param1, s32 battleType) {
    Encounter *encounter;
    BattleSetup *setup = BattleSetup_New(HEAP_ID_FIELD, battleType);

    FieldBattleDTO_InitWithPartyOrderFromSave(setup, fieldSystem, param1);

    encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);

    FieldSystem_CreateTask(fieldSystem, sub_02047220, encounter);
}

void Encounter_NewVsLinkWithRecordingAndParty(FieldSystem *fieldSystem, Party *party, s32 battleType) {
    Encounter *encounter;
    BattleSetup *setup = BattleSetup_New(HEAP_ID_FIELD, battleType);

    FieldBattleDTO_InitWithPartyOrder(setup, fieldSystem, party, NULL);

    encounter = Encounter_New(setup, EncEffects_CutInEffect(setup), EncEffects_BGM(setup), NULL);

    FieldSystem_CreateTask(fieldSystem, sub_02047220, encounter);
}

static void sub_020472F4(FieldSystem *fieldSystem, BattleSetup *setup) {
    Pokemon *mon;
    u32 battleType = setup->flags;
    u32 winFlag = setup->winFlag;

    if (battleType & BATTLE_TYPE_LINK || battleType & BATTLE_TYPE_TOWER) {
        return;
    }

    if (battleType == BATTLE_TYPE_NONE || battleType == BATTLE_TYPE_8 || battleType == (BATTLE_TYPE_DOUBLES | BATTLE_TYPE_MULTI | BATTLE_TYPE_6)) {
        if (winFlag == BATTLE_OUTCOME_WIN) {
            GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK8);
        } else if (winFlag == BATTLE_OUTCOME_MON_CAUGHT) {
            mon = Party_GetMonByIndex(setup->party[BATTLER_ENEMY], 0);
            if (Pokedex_ConvertToCurrentDexNo(FALSE, GetMonData(mon, MON_DATA_SPECIES, NULL)) != 0) {
                GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK9);
            } else {
                GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK10);
            }
        }
    } else if ((battleType & BATTLE_TYPE_TRAINER) || (battleType & BATTLE_TYPE_INGAME_PARTNER)) {
        if (winFlag == BATTLE_OUTCOME_WIN) {
            GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK11);
        }
    } else if ((battleType & BATTLE_TYPE_SAFARI || battleType & BATTLE_TYPE_PAL_PARK) && winFlag == BATTLE_OUTCOME_MON_CAUGHT) {
        mon = Party_GetMonByIndex(setup->party[BATTLER_ENEMY], 0);
        if (Pokedex_ConvertToCurrentDexNo(FALSE, GetMonData(mon, MON_DATA_SPECIES, NULL)) != 0) {
            GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK9);
        } else {
            GameStats_AddSpecial(Save_GameStats_Get(fieldSystem->saveData), GAME_STAT_UNK10);
        }
    }
}

static void sub_020473CC(FieldSystem *fieldSystem, BattleSetup *setup) {
    Pokemon *mon;
    u32 battleType = setup->flags;
    u32 winFlag = setup->winFlag;

    if (battleType & BATTLE_TYPE_LINK || battleType & BATTLE_TYPE_TOWER || battleType & BATTLE_TYPE_PAL_PARK) {
        return;
    }
    if (battleType == BATTLE_TYPE_NONE || battleType == BATTLE_TYPE_8 || battleType == (BATTLE_TYPE_DOUBLES | BATTLE_TYPE_MULTI | BATTLE_TYPE_6) || battleType == BATTLE_TYPE_SAFARI) {
        if (winFlag == BATTLE_OUTCOME_WIN) {
            fieldSystem->unk76++;
            if (fieldSystem->unk76 < 5) {
                return;
            }
            mon = Party_GetMonByIndex(setup->party[BATTLER_ENEMY], 0);
            JournalEntry_SaveData(fieldSystem->journalEntry, JournalEntry_CreateEventMonDefeated(Save_PlayerData_GetIGTAddr(fieldSystem->saveData), GetMonData(mon, MON_DATA_SPECIES, NULL), GetMonData(mon, MON_DATA_GENDER, NULL), setup->unk160, HEAP_ID_FIELD), 2);
        } else if (winFlag == BATTLE_OUTCOME_MON_CAUGHT) {
            mon = Party_GetMonByIndex(setup->party[setup->unk170], 0);
            JournalEntry_SaveData(fieldSystem->journalEntry, JournalEntry_CreateEventMonCaught(Save_PlayerData_GetIGTAddr(fieldSystem->saveData), GetMonData(mon, MON_DATA_SPECIES, NULL), GetMonData(mon, MON_DATA_GENDER, NULL), setup->unk160, HEAP_ID_FIELD), 2);
        }
    } else if ((battleType & BATTLE_TYPE_TRAINER) || (battleType & BATTLE_TYPE_INGAME_PARTNER)) {
        if (winFlag == BATTLE_OUTCOME_WIN) {
            JournalEntry_CreateAndSaveEventTrainer(fieldSystem->journalEntry, fieldSystem->location->mapId, setup->trainerId[BATTLER_ENEMY], HEAP_ID_FIELD);
        }
    }
}
