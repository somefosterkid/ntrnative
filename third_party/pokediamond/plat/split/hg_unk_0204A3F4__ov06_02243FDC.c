#include "unk_0204A3F4.h"

#include "global.h"

#include "assert.h"
#include "frontier_data.h"
#include "game_stats.h"
#include "heap.h"
#include "launch_application.h"
#include "math_util.h"
#include "party.h"
#include "player_avatar.h"
#include "player_data.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "save_local_field_data.h"
#include "save_vars_flags.h"
#include "scrcmd_9.h"
#include "sys_flags.h"
#include "sys_vars.h"
#include "unk_0202D230.h"
#include "save_frontier.h"
#include "unk_02030A98.h"
#include "unk_0204B538.h"
#include "unk_02066EDC.h"

typedef struct SpeciesAndItem {
    u16 species;
    u16 item;
} SpeciesAndItem;

u32 FrontierFieldSystem_0204B318(FrontierFieldSystem *frontierFsys);
static void FrontierFieldSystem_SetFrontierMons(FrontierFieldSystem *frontierFsys, SaveData *saveData, BOOL isWifiRoom);
BOOL TryGiveTowerRibbons(SaveData *saveData, u32 ribbon, FrontierFieldSystem *frontierFsys);

extern const u8 WifiBattlePointRewards[12];
extern const u8 _020FBF8C[12];
extern const u8 RegularBattlePointRewards[8];
extern const u8 LinkBattlePointRewards[8];

u32 NumMonsForTowerMode(u32 towerMode);

BOOL SpeciesAndItem_Contains(SpeciesAndItem *validMons, u32 species, u32 item, s32 partySize);

BOOL SpeciesAndItem_ValidateUnique(SpeciesAndItem *mons, s32 size);

BOOL SpeciesAndItem_ValidateAllUnique(SpeciesAndItem *validMons, u32 numRequired, s32 numValid, s32 n);

BOOL PartyIsValidForFrontier(u16 numRequired, SaveData *saveData, BOOL checkDuplicateItems);

void ResetSystem(void);

void sub_0204A698(BattleTowerSave *save);

BOOL sub_0204A6A0(BattleTowerSave *save);

void sub_0204A6A8(FieldSystem *fieldSystem);

void sub_0204A6E8(FieldSystem *fieldSystem);

u32 sub_0204A6F8(SaveData *saveData, u32 towerMode);

void sub_0204A730(SaveData *saveData, u8 a1);

u16 sub_0204A750(SaveData *saveData);

u32 sub_0204A764(SaveData *saveData);

u16 sub_0204A800(SaveData *saveData);

void FrontierFieldSystem_0204A810(FrontierFieldSystem **frontierFsys);

FrontierFieldSystem *FrontierFieldSystem_New(SaveData *saveData, BOOL resumeFromPrevious, u32 towerMode);

void FrontierFieldSystem_Free(FrontierFieldSystem *frontierFsys);

void FrontierFieldSystem_0204AA58(FrontierFieldSystem *frontierFsys, TaskManager *taskManager, void *a2);

BOOL FrontierFieldSystem_0204AA78(FrontierFieldSystem *frontierFsys, void **a1, SaveData *saveData);

u32 FrontierFieldSystem_PartyHasDuplicateSpeciesOrItems(FrontierFieldSystem *frontierFsys, SaveData *saveData);

BOOL FrontierTrainerAlreadyInCurrentRound(u16 *existingIDs, u32 frontierTrainerID, u16 comparisons);

void FrontierFieldSystem_SetRandomFrontierTrainers(FrontierFieldSystem *frontierFsys, SaveData *saveData);

u8 FrontierFieldSystem_GetFrontierBattleNumber(FrontierFieldSystem *frontierFsys);

BOOL FrontierFieldSystem_0204AC7C(FrontierFieldSystem *frontierFsys);

void sub_0204ACA0(FrontierFieldSystem *frontierFsys, SaveData *saveData, BOOL unused_2, u16 unused_3);

void FrontierFieldSystem_0204AD04(FrontierFieldSystem *frontierFsys, SaveData *saveData);

void FrontierFieldSystem_0204AE20(FrontierFieldSystem *frontierFsys, SaveData *saveData);

void FrontierFieldSystem_0204AF2C(FrontierFieldSystem *frontierFsys);

void FrontierFieldSystem_0204AFE0(FrontierFieldSystem *frontierFsys);

u32 FrontierFieldSystem_0204B044(FrontierFieldSystem *frontierFsys, u32 a1);

u32 FrontierFieldSystem_GetBattleTowerMode(FrontierFieldSystem *frontierFsys);

u32 FrontierFieldSystem_GetPalmerDefeated(FrontierFieldSystem *frontierFsys);

u32 FrontierFieldSystem_AwardTowerBattlePoints(FrontierFieldSystem *frontierFsys);

BOOL FrontierFieldSystem_0204B0E0(FrontierFieldSystem *frontierFsys, SaveData *saveData);

u32 FrontierFieldSystem_0204B120(FrontierFieldSystem *frontierFsys, SaveData *saveData, u32 a2);

BOOL FrontierFieldSystem_TryGivePalmerRibbons(FrontierFieldSystem *frontierFsys, SaveData *saveData);

BOOL FrontierFieldSystem_TryGiveOtherTowerRibbons(FrontierFieldSystem *frontierFsys, SaveData *saveData);

u16 FrontierFieldSystem_0204B258(FrontierFieldSystem *frontierFsys, SaveData *saveData);

BOOL TryGiveTowerRibbons(SaveData *saveData, u32 ribbon, FrontierFieldSystem *a2) {
    u8 value = TRUE;
    Party *party = SaveArray_Party_Get(saveData);
    u8 count = 0;
    for (s32 i = 0; i < a2->numMons; i++) {
        Pokemon *mon = Party_GetMonByIndex(party, a2->partyMonIndexes[i]);
        if (GetMonData(mon, ribbon, NULL) == FALSE) {
            SetMonData(mon, ribbon, &value);
            count++;
        }
    }
    if (count == 0) {
        return FALSE;
    } else {
        return TRUE;
    }
}

u32 FrontierFieldSystem_0204B318(FrontierFieldSystem *frontierFsys);

void SetFrontierMon(FrontierPokemon *frontierMon, Pokemon *mon);

void FrontierFieldSystem_SetFrontierMons(FrontierFieldSystem *frontierFsys, SaveData *saveData, BOOL isWifiRoom);

u8 GetFrontierTrainerIVs(u32 frontierTrainerIndex);

u16 FrontierFieldSystem_0204B510(FrontierFieldSystem *frontierFsys);
