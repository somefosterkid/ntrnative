/* aliasfix (rn1): D/P `MapObject_GetXCoord` is NOT Platinum `BattleSystem_GetPCBoxes` (pair audit: contradicted). Platinum's prototype of BattleSystem_GetPCBoxes under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_MAPOBJECT_GETXCOORD_H
#define DPCALL_MAPOBJECT_GETXCOORD_H

#include "battle/battle_system.h"

PCBoxes *MapObject_GetXCoord(BattleSystem *battleSys);

#endif
