#ifndef POKEDIAMOND_UNK_02009EAC_H
#define POKEDIAMOND_UNK_02009EAC_H

#include "global.h"

#include "NNS_g2d.h"
#include "heap.h"

struct OamData {
    NNSG2dOamManagerInstance oamManagers[2];
    enum HeapID heapID;
};

void RenderOam_Init(s32 param0,
    s32 param1,
    s32 param2,
    s32 param3,
    u32 param4,
    u32 param5,
    u32 param6,
    u32 param7,
    enum HeapID heapID);
void InitOamData(s32 param0,
    s32 param1,
    s32 param2,
    s32 param3,
    u32 param4,
    u32 param5,
    u32 param6,
    u32 param7,
    enum HeapID heapID);
void ApplyAndResetOamManagerBuffer(void);
void DeinitOamData(void);
void RenderOam_InitSurface(void *param0, u32 *param1, u32 param2, void *param3);
NNSG2dOamManagerInstance *GetOamManager(u32 screen);
void RenderOam_ClearMain(enum HeapID heapID);
void RenderOam_ClearSub(enum HeapID heapID);
u32 EntryOamManagerOamWithAffineIdxMainScreen(u32 param0, u32 param1);
u32 EntryOamManagerOamWithAffineIdxSubScreen(u32 param0, u32 param1);
u32 EntryOamManagerAffineMainScreen(u32 param0);
u32 EntryOamManagerAffineSubScreen(u32 param0);

#endif // POKEDIAMOND_UNK_02009EAC_H
