#include "pch/global_pch.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "fx_util.h"
#include "heap.h"
#include "narc.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "notwin/ov05_bdhc.h"

BOOL sub_0201C878(VecFx32 point, VecFx32 trianglePoint0, VecFx32 trianglePoint1, VecFx32 trianglePoint2);

void BDHC_InitCandidateObjectHeightsArray(BDHCCandidateObjectHeight *candidateObjectHeights);
void ov05_021F4184(NARC *narc, BDHC *bdhc);
void BDHC_LoadPoints(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void BDHC_LoadNormals(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void ov05_021F41BC(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void BDHC_LoadPlates(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void BDHC_LoadStrips(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void ov05_021F41F0(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);

void BDHC_GetPointsFromPlate(const BDHC *bdhc, u16 plateIndex, VecFx32 *platePoints);

void BDHC_GetNormalFromPlate(const BDHC *bdhc, u16 plateIndex, VecFx32 *normal);

BOOL BDHC_FindStripIndexByScanline(const BDHCStrip *strips, const u16 stripsCount, const fx32 scanline, u16 *stripIndex);

BOOL CalculateObjectHeight(const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, const BDHC *bdhc, fx32 *newObjectHeight);

void BDHC_LoadHeader(NARC *narc, BDHCHeader *bdhcHeader);

#define BDHC_ALIGN_OFFSET(offset)    \
    {                                \
        u8 rem = (offset) % 4;       \
        if (rem) {                   \
            (offset) += rem;         \
        }                            \
    }

void BDHC_PrepareBuffers(const BDHCHeader *bdhcHeader, BDHC *bdhc, void **buffer);

void BDHC_LazyLoadTask(SysTask *sysTask, void *sysTaskParam)
{
    BOOL subTaskCompleted;
    BDHCLoaderTaskContext *ctx = (BDHCLoaderTaskContext *)sysTaskParam;

    if (ctx->killLoadTask == TRUE) {
        ctx->currentSubTask = BDHC_LOADER_SUBTASK_END_TASK;
    }

    switch (ctx->currentSubTask) {
    case BDHC_LOADER_SUBTASK_PREPARE_FILE_LOAD:
        if (*ctx->mapModelLoadTaskRunning) {
            subTaskCompleted = FALSE;
            break;
        }

        BDHC_LoadHeader(ctx->landDataNARC, &ctx->bdhcHeader);
        BDHC_PrepareBuffers(&ctx->bdhcHeader, ctx->bdhc, (void **)&ctx->buffer);
        subTaskCompleted = TRUE;
        break;
    case BDHC_LOADER_SUBTASK_LOAD_FILE:
        ov05_021F4184(ctx->landDataNARC, ctx->bdhc);
        BDHC_LoadPoints(ctx->landDataNARC, ctx->bdhc, &ctx->bdhcHeader);
        BDHC_LoadNormals(ctx->landDataNARC, ctx->bdhc, &ctx->bdhcHeader);
        ov05_021F41BC(ctx->landDataNARC, ctx->bdhc, &ctx->bdhcHeader);
        BDHC_LoadPlates(ctx->landDataNARC, ctx->bdhc, &ctx->bdhcHeader);
        BDHC_LoadStrips(ctx->landDataNARC, ctx->bdhc, &ctx->bdhcHeader);
        ov05_021F41F0(ctx->landDataNARC, ctx->bdhc, &ctx->bdhcHeader);
        subTaskCompleted = TRUE;
        break;
    case BDHC_LOADER_SUBTASK_END_TASK:
        *ctx->loadTaskRunning = FALSE;
        Heap_Free((void *)sysTaskParam);
        SysTask_Done(sysTask);
        return;
    }

    if (subTaskCompleted == TRUE) {
        ctx->currentSubTask++;

        if (ctx->currentSubTask == BDHC_LOADER_SUBTASK_END_TASK) {
            ctx->bdhc->loaded = TRUE;
        }
    }
}

void BDHC_Load(NARC *narc, const int bdhcSize, BDHC *bdhc, u8 *buffer);

void BDHC_KillLoad(SysTask *sysTask);
