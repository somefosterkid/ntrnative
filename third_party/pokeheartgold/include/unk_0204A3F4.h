#ifndef POKEHEARTGOLD_UNK_0204A3F4_H
#define POKEHEARTGOLD_UNK_0204A3F4_H

#include "field_system.h"
#include "scrcmd_9.h"

BOOL PartyIsValidForFrontier(u16 numRequired, SaveData *saveData, BOOL checkDuplicateItems);
void ResetSystem(void);
void sub_0204A698(struct BattleTowerSave *save);
BOOL sub_0204A6A0(struct BattleTowerSave *save);
void sub_0204A6A8(FieldSystem *fieldSystem);
void sub_0204A6E8(FieldSystem *fieldSystem);
u32 sub_0204A6F8(SaveData *saveData, u32 a1);
void sub_0204A730(SaveData *saveData, u8 a1);
u16 sub_0204A750(SaveData *saveData);
u32 sub_0204A764(SaveData *saveData);
u16 sub_0204A800(SaveData *saveData);
void FrontierFieldSystem_0204A810(BattleTower **frontierFsys);
BattleTower *FrontierFieldSystem_New(SaveData *saveData, BOOL resumeFromPrevious, u32 a2);
void FrontierFieldSystem_Free(BattleTower *frontierFsys);
void FrontierFieldSystem_0204AA58(BattleTower *frontierFsys, TaskManager *taskManager, void *a2);
BOOL FrontierFieldSystem_0204AA78(BattleTower *frontierFsys, void **a1, SaveData *saveData);
u32 FrontierFieldSystem_PartyHasDuplicateSpeciesOrItems(BattleTower *frontierFsys, SaveData *saveData);
void FrontierFieldSystem_SetRandomFrontierTrainers(BattleTower *frontierFsys, SaveData *saveData);
u8 FrontierFieldSystem_GetFrontierBattleNumber(BattleTower *frontierFsys);
BOOL FrontierFieldSystem_0204AC7C(BattleTower *frontierFsys);
void FrontierFieldSystem_0204AD04(BattleTower *frontierFsys, SaveData *saveData);
void FrontierFieldSystem_0204AE20(BattleTower *frontierFsys, SaveData *saveData);
void FrontierFieldSystem_0204AF2C(BattleTower *frontierFsys);
void FrontierFieldSystem_0204AFE0(BattleTower *frontierFsys);
u32 FrontierFieldSystem_0204B044(BattleTower *frontierFsys, u32 a1);
u32 FrontierFieldSystem_GetBattleTowerMode(BattleTower *frontierFsys);
u32 FrontierFieldSystem_GetPalmerDefeated(BattleTower *frontierFsys);
u32 FrontierFieldSystem_AwardTowerBattlePoints(BattleTower *frontierFsys);
BOOL FrontierFieldSystem_0204B0E0(BattleTower *frontierFsys, SaveData *saveData);
u32 FrontierFieldSystem_0204B120(BattleTower *frontierFsys, SaveData *saveData, u32 a2);
BOOL FrontierFieldSystem_TryGivePalmerRibbons(BattleTower *frontierFsys, SaveData *saveData);
BOOL FrontierFieldSystem_TryGiveOtherTowerRibbons(BattleTower *frontierFsys, SaveData *saveData);
u16 FrontierFieldSystem_0204B258(BattleTower *frontierFsys, SaveData *saveData);
u8 GetFrontierTrainerIVs(u32 frontierTrainerIndex);
u16 FrontierFieldSystem_0204B510(BattleTower *frontierFsys);

#endif // POKEHEARTGOLD_UNK_0204A3F4_H
