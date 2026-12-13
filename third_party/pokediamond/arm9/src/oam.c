#include "oam.h"

#include "global.h"

#include "GX_g2.h"
#include "MI_memory.h"
#include "heap.h"

extern void IsObjectInView(void);
extern void InitRenderSurface(void *param0,
    u32 *param1,
    u32 (*param2)(u32, u32),
    u32 (*param3)(u32),
    void (*param4)(void),
    u32 param5,
    void *param6);
extern void Utility_Clear2DMainOAM(enum HeapID heapID);
extern void Utility_Clear2DSubOAM(enum HeapID heapID);

struct OamData *oamData;

void RenderOam_Init(s32 param0,
    s32 param1,
    s32 param2,
    s32 param3,
    u32 param4,
    u32 param5,
    u32 param6,
    u32 param7,
    enum HeapID heapID) {
    s32 r0;
    if (param0 < 4) {
        r0 = 4;
        if (param1 > 0x7c) {
            param1 = param1 - (4 - param0);
        }
    } else {
        r0 = param0;
    }

    s32 r2;
    if (param2 < 1) {
        r2 = 1;
        if (param3 > 0x1e) {
            param3 = param3 - (1 - param2);
        }
    } else {
        r2 = param2;
    }

    InitOamData(r0, param1, r2, param3, param4, param5, param6, param7, heapID);
}

void InitOamData(s32 param0,
    s32 param1,
    s32 param2,
    s32 param3,
    u32 param4,
    u32 param5,
    u32 param6,
    u32 param7,
    enum HeapID heapID) {
    GF_ASSERT(oamData == NULL);
    oamData = Heap_Alloc(heapID, sizeof(struct OamData));
    GF_ASSERT(oamData);

    oamData->heapID = heapID;

    GF_ASSERT(NNS_G2dGetNewOamManagerInstance(
        &oamData->oamManagers[0], (u16)param0, (u16)param1, (u16)param2, (u16)param3, 0));
    GF_ASSERT(NNS_G2dGetNewOamManagerInstance(
        &oamData->oamManagers[1], (u16)param4, (u16)param5, (u16)param6, (u16)param7, 1));
}

void ApplyAndResetOamManagerBuffer(void) {
    if (oamData != NULL) {
        NNS_G2dApplyAndResetOamManagerBuffer(&oamData->oamManagers[0]);
        NNS_G2dApplyAndResetOamManagerBuffer(&oamData->oamManagers[1]);
    }
}

void DeinitOamData(void) {
    GF_ASSERT(oamData);

    RenderOam_ClearMain(oamData->heapID);
    RenderOam_ClearSub(oamData->heapID);

    Heap_Free(oamData);
    oamData = NULL;
}

void RenderOam_InitSurface(void *param0, u32 *param1, u32 param2, void *param3) {
    GF_ASSERT(oamData);

    if (param2 == 1) {
        InitRenderSurface(param0, param1, EntryOamManagerOamWithAffineIdxMainScreen, EntryOamManagerAffineMainScreen, IsObjectInView, param2, param3);
        return;
    }

    InitRenderSurface(param0, param1, EntryOamManagerOamWithAffineIdxSubScreen, EntryOamManagerAffineSubScreen, IsObjectInView, param2, param3);
}

NNSG2dOamManagerInstance *GetOamManager(u32 screen) {
    GF_ASSERT(oamData);
    if (screen == 0) {
        return &oamData->oamManagers[0];
    } else {
        return &oamData->oamManagers[1];
    }
}

void RenderOam_ClearMain(enum HeapID heapID) {
    Utility_Clear2DMainOAM(heapID);
}

void RenderOam_ClearSub(enum HeapID heapID) {
    Utility_Clear2DSubOAM(heapID);
}

u32 EntryOamManagerOamWithAffineIdxMainScreen(u32 param0, u32 param1) {
    u32 res = NNS_G2dEntryOamManagerOamWithAffineIdx(&oamData->oamManagers[0], param0, param1);
    GF_ASSERT(res);

    return res;
}

u32 EntryOamManagerOamWithAffineIdxSubScreen(u32 param0, u32 param1) {
    u32 res = NNS_G2dEntryOamManagerOamWithAffineIdx(&oamData->oamManagers[1], param0, param1);
    GF_ASSERT(res);

    return res;
}

u32 EntryOamManagerAffineMainScreen(u32 param0) {
    u32 res = NNS_G2dEntryOamManagerAffine(&oamData->oamManagers[0], param0);
    GF_ASSERT(res != 0xFFFE);

    return res;
}

u32 EntryOamManagerAffineSubScreen(u32 param0) {
    u32 res = NNS_G2dEntryOamManagerAffine(&oamData->oamManagers[1], param0);
    GF_ASSERT(res != 0xFFFE);

    return res;
}
