/* aliasfix (rn1): D/P `SaveStruct23_GetSubstruct1` is NOT Platinum `SaveData_GetBattleFrontier` (pair audit: mixed). Platinum's prototype of SaveData_GetBattleFrontier under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_SAVESTRUCT23_GETSUBSTRUCT1_H
#define DPCALL_SAVESTRUCT23_GETSUBSTRUCT1_H

#include "battle_frontier_save.h"

BattleFrontierSave *SaveStruct23_GetSubstruct1(SaveData *saveData);

#endif
