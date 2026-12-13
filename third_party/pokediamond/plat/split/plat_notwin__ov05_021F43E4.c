/* D/P BDHC: no Platinum/HGSS twin (D/P BDHC is the older triangle/grid format); types: notwin/ov05_bdhc.h */
#include "constants/heap.h"

#include "heap.h"
#include "notwin/ov05_bdhc.h"
#include "sys_task.h"

void BDHC_LazyLoadTask(SysTask *sysTask, void *sysTaskParam);

SysTask *ov05_021F43E4(NARC *landDataNARC, const int bdhcSize, BDHC *bdhc, BOOL *loadTaskRunning, u8 **buffer, BOOL *mapModelLoadTaskRunning)
{
    BDHCLoaderTaskContext *ctx = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(BDHCLoaderTaskContext));

    ctx->currentSubTask = BDHC_LOADER_SUBTASK_PREPARE_FILE_LOAD;
    ctx->landDataNARC = landDataNARC;
    ctx->dummyAC = bdhcSize;
    ctx->bdhc = bdhc;
    ctx->loadTaskRunning = loadTaskRunning;
    ctx->killLoadTask = FALSE;
    ctx->dummy68 = FALSE;
    ctx->dummy48 = 0;
    ctx->buffer = *buffer;
    ctx->mapModelLoadTaskRunning = mapModelLoadTaskRunning;

    return SysTask_Start(BDHC_LazyLoadTask, ctx, 1);
}
