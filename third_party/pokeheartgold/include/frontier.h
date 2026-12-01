#ifndef POKEHEARTGOLD_FRONTIER_TOP_H
#define POKEHEARTGOLD_FRONTIER_TOP_H

#include "global.h"
#include "overlay_manager.h"

s32 Frontier_Init(OverlayManager *arg0);

s32 Frontier_Exit(OverlayManager *arg0);

struct BattleFrontier;
void Frontier_LaunchApplication(struct BattleFrontier *frontier, OverlayManagerTemplate *ovyTemp, void *args, u32 a3, void (*func)(void *));

void sub_02096854(struct BattleFrontier *frontier, s8 sceneID, s16 offsetID);


#endif // POKEHEARTGOLD_FRONTIER_H
