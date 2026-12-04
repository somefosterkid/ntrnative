#ifndef POKEHEARTGOLD_FRONTIER_MAP_H
#define POKEHEARTGOLD_FRONTIER_MAP_H

#include "global.h"
#include "gf_3d_vramman.h"
#include "sys_task.h"
#include "constants/heap.h"

struct FrontierGraphics;
void FrontierMap_Free(struct FrontierGraphics *graphics);

void FrontierMap_VBlank(void *param);

void ov80_02238AAC(SysTask *task, void *data);

void ov80_02238AB0(SysTask *param0, void *param1);

void FrontierMap_Update(SysTask *param0, void *param1);


struct FrontierMapInternal;
void FrontierMap_LoadPaletteData(struct FrontierMapInternal *map);

void ov80_02238FA0(void *arg0);

GF3DVramMan *ov80_022392DC(enum HeapID arg0);

void ov80_02239384(void *arg0);

#if defined(SDK_PORT) || defined(NONMATCHING)
struct FrontierGraphics;
struct UnkStruct_ov63_0222BEC0_t;
void ov80_022395E8(struct FrontierGraphics *arg0, s32 arg1, struct UnkStruct_ov63_0222BEC0_t **arg2, void **arg3);
#else
void ov80_022395E8(void *arg0, s32 arg1, s32 *arg2, s32 *arg3);
#endif

#endif // POKEHEARTGOLD_FRONTIER_MAP_H
