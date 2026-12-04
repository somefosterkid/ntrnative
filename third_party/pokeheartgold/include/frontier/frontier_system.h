#ifndef POKEHEARTGOLD_FRONTIER_SYSTEM_H
#define POKEHEARTGOLD_FRONTIER_SYSTEM_H

#include "global.h"

#include "constants/heap.h"

#include "frontier_graphics.h"

#include "message_format.h"

struct FrontierScriptManager;
FrontierGraphics *FrontierSystem_GetFrontierMap(struct FrontierScriptManager *frontierSystem);
void ov80_0222AA7C(struct FrontierScriptManager *scriptMan, u16 arg1, enum HeapID arg2);

#endif // POKEHEARTGOLD_FRONTIER_SYSTEM_H
