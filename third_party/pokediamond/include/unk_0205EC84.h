#ifndef POKEDIAMOND_UNK_0205EC84_H
#define POKEDIAMOND_UNK_0205EC84_H

#include "save_vars_flags.h"

void sub_0205ECD4(struct SaveVarsFlags *state);
BOOL SystemFlag_CheckBagAcquired(struct SaveVarsFlags *state);
BOOL sub_0205ECEC(struct SaveVarsFlags *state);
void sub_0205ECFC(struct SaveVarsFlags *state);
BOOL SystemFlag_CheckGameCompleted(struct SaveVarsFlags *state);
void sub_0205ED1C(struct SaveVarsFlags *state);
void SystemFlag_ClearHasPartner(struct SaveVarsFlags *state);
BOOL Save_VarsFlags_CheckHaveFollower(struct SaveVarsFlags *state);
void sub_0205ED4C(struct SaveVarsFlags *state);
void sub_0205ED5C(struct SaveVarsFlags *state);
BOOL sub_0205ED6C(struct SaveVarsFlags *state);
void SystemFlag_SetVsSeekerUsed(struct SaveVarsFlags *state);
void SystemFlag_ClearVsSeekerUsed(struct SaveVarsFlags *state);
BOOL SystemFlag_CheckVsSeekerUsed(struct SaveVarsFlags *state);
void sub_0205EDAC(struct SaveVarsFlags *state);
void SystemFlag_SetDiggingForFossils(struct SaveVarsFlags *state);
void SystemFlag_SetSphereAcquired(struct SaveVarsFlags *state);
void SystemFlag_SetCreatedSecretBase(struct SaveVarsFlags *state);
void sub_0205EDE8(struct SaveVarsFlags *state);
void sub_0205EDF8(struct SaveVarsFlags *state);
void sub_0205EE08(struct SaveVarsFlags *state, u32 a1);
BOOL sub_0205EE60(struct SaveVarsFlags *state, u32 a1);
BOOL SystemFlag_CheckUnlockedVsSeekerLevel(struct SaveVarsFlags *state, u32 a1);
s32 SystemFlag_GetAltMusicForHeader(struct SaveVarsFlags *state, s32 a1);
void sub_0205F154(struct SaveVarsFlags *state);
void SystemVars_GetEternaGymFlowerClockState(struct SaveVarsFlags *state);
BOOL sub_0205F174(struct SaveVarsFlags *state);
BOOL SystemFlag_CheckContestHallVisited(struct SaveVarsFlags *state);
BOOL sub_0205F194(struct SaveVarsFlags *state);
BOOL sub_0205F1A4(struct SaveVarsFlags *state);
BOOL sub_0205F1B4(struct SaveVarsFlags *state);
void sub_0205F1C4(struct SaveVarsFlags *state);
void sub_0205F1D4(struct SaveVarsFlags *state);
BOOL SystemFlag_CheckPoketchHidden(struct SaveVarsFlags *state);
void Save_VarsFlags_SetSafariSysFlag(struct SaveVarsFlags *state);
void Save_VarsFlags_ClearSafariSysFlag(struct SaveVarsFlags *state);
BOOL Save_VarsFlags_CheckSafariSysFlag(struct SaveVarsFlags *state);
void sub_0205F224(struct SaveVarsFlags *state);
void sub_0205F234(struct SaveVarsFlags *state);
BOOL Save_VarsFlags_CheckPalParkSysFlag(struct SaveVarsFlags *state);
void sub_0205F254(struct SaveVarsFlags *state);
BOOL sub_0205F264(struct SaveVarsFlags *state, u32 op);
void sub_0205F274(struct SaveVarsFlags *state);
void sub_0205F284(struct SaveVarsFlags *state);
BOOL sub_0205F294(struct SaveVarsFlags *state);
void sub_0205F2A4(struct SaveVarsFlags *state);
void sub_0205F2B4(struct SaveVarsFlags *state);
BOOL sub_0205F2C4(struct SaveVarsFlags *state);
BOOL sub_0205F2D4(struct SaveVarsFlags *state, u32 op);
BOOL SystemFlag_HandleFirstArrivalToZone(struct SaveVarsFlags *state, u32 op, u16 flag_id);
void sub_0205F304(struct SaveVarsFlags *state);

#endif // POKEDIAMOND_UNK_0205EC84_H
