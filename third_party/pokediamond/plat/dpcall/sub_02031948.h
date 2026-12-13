/* aliasfix (rn1): D/P `sub_02031948` is NOT Platinum `CommManager_StartBattleServer` (pair audit: ok). Platinum's prototype of CommManager_StartBattleServer under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_SUB_02031948_H
#define DPCALL_SUB_02031948_H

#include "comm_manager.h"

void sub_02031948(SaveData *saveData, int commType, int contestRegulation, const BattleRegulation *battleRegulation, BOOL unusedBool);

#endif
