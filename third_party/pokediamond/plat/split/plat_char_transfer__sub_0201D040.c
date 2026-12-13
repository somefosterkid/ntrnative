#include "char_transfer.h"

#include <nitro/gx.h>
#include <nnsys.h>

#include "heap.h"
#include "vram_transfer.h"

#define CHAR_RESOURCE_ID_NONE -1
#define CHAR_TRANSFER_SHIFT   8

enum CharTransferTaskState {
    CTT_INIT = 0,
    CTT_IN_PROGRESS,
    CTT_WAITING_FOR_VRAM,
    CTT_VRAM_READY,
    CTT_VRAM_COPIED,
};

typedef struct CharTransferTask {
    NNSG2dCharacterData *data;
    NNS_G2D_VRAM_TYPE vramType;
    u8 done;
    u32 resourceID;
    NNSG2dImageProxy imageProxy;
    u32 baseAddrMain;
    u32 baseAddrSub;
    u8 state;
    BOOL useHardwareMappingType;
    BOOL atEnd;
    BOOL hasRange;
    u32 regionSizeMain;
    u32 regionSizeSub;
} CharTransferTask;

typedef struct CharTransferTaskManager {
    CharTransferTask *tasks;
    int capacity;
    int length;
    u32 offsetMain;
    u32 offsetSub;
    s32 vramSizeMain;
    s32 vramSizeSub;
    s32 freeSizeMain;
    s32 freeSizeSub;
    u32 numBlocksMain;
    u32 numBlocksSub;
    u32 blockSizeMain;
    u32 blockSizeSub;
    u8 *bufMain;
    u8 *bufSub;
} CharTransferTaskManager;

void InitTransferTask(CharTransferTask *task);
BOOL InitTransferTaskFromTemplate(const CharTransferTaskTemplate *template, CharTransferTask *task);
void ResetTransferTask(CharTransferTask *task);
BOOL ReserveAndTransfer(CharTransferTask *task);
BOOL ReserveAndTransferFromHead(CharTransferTask *task);
BOOL ReserveAndTransferFromTail(CharTransferTask *task);
void ReserveTransferRangeByOffsetAndSize(NNS_G2D_VRAM_TYPE vramType, u32 offsetMain, u32 offsetSub, u32 sizeMain, u32 sizeSub);
void ClearTransferTaskRange(CharTransferTask *task);
CharTransferTask *FindNextFreeTask(void);
CharTransferTask *FindTransferTaskByImageProxy(const NNSG2dImageProxy *search);
CharTransferTask *FindTransferTaskByResourceID(int resourceID);
GXOBJVRamModeChar UpdateMappingTypeFromHardware(CharTransferTask *task, NNS_G2D_VRAM_TYPE vramType);
void SetBaseAddresses(CharTransferTask *task, u32 baseAddrMain, u32 baseAddrSub);
void UpdateBaseAddresses(CharTransferTask *task, u32 offsetMain, u32 offsetSub);
void UpdateVramCapacities(void);
BOOL TryGetFreeTransferSpace(int vramType, u32 *outOffsetMain, u32 *outOffsetSub, u32 size, u32 *outSizeMain, u32 *outSizeSub);
void LoadImageMapping(CharTransferTask *task);
void LoadImageMappingForScreen(CharTransferTask *task, NNS_G2D_VRAM_TYPE vramType);
void LoadImageVramTransfer(CharTransferTask *task);
void LoadImageVramTransferForScreen(CharTransferTask *task, int vramType);

int AlignToBlockSize(int size, int blockSize, BOOL rightAlign);
int CalcBlockMaximum(int size, int blockSize);
int CalcBlockOffset(int blockNum, int blockSize);
void CalcByteAndBitIndices(int val, u32 *top, u8 *bottom);
void FixOffsetAndSize(u32 base, u32 offset, u32 size, int *outOffset, int *outSize);
u32 GetNumBlocks(u8 *buf);

void InitTransferBuffers(u32 numBlocksMain, u32 numBlocksSub, enum HeapID heapID);
void FreeBlockTransferBuffer(u8 *buf);
void ReserveTransferRange(u32 start, u32 count, u8 *buf);
void ReserveVramSpace(u32 size, NNS_G2D_VRAM_TYPE vramType);
void ClearTransferRange(u32 start, u32 count, u8 *buf);
void ClearTransferBuffer(u8 *buf);
void ClearBothTransferBuffers(void);
u32 FindAvailableTransferRange(u32 size, u8 *buf);
BOOL TryGetDestOffsets(u32 size, NNS_G2D_VRAM_TYPE vramType, u32 *outOffsetMain, u32 *outOffsetSub);

extern CharTransferTaskManager *sTaskManager;

void CharTransfer_Init(const CharTransferTemplate *template)
{
    CharTransfer_InitWithVramModes(template, GX_GetOBJVRamModeChar(), GXS_GetOBJVRamModeChar());
}

void CharTransfer_InitWithVramModes(const CharTransferTemplate *template, GXOBJVRamModeChar modeMain, GXOBJVRamModeChar modeSub)
{
    if (sTaskManager == NULL) {
        sTaskManager = Heap_Alloc(template->heapID, sizeof(CharTransferTaskManager));
        MI_CpuClear32(sTaskManager, sizeof(CharTransferTaskManager));

        sTaskManager->capacity = template->maxTasks;
        sTaskManager->tasks = Heap_Alloc(template->heapID, sizeof(CharTransferTask) * sTaskManager->capacity);
        for (int i = 0; i < template->maxTasks; i++) {
            InitTransferTask(sTaskManager->tasks + i);
        }

        sTaskManager->blockSizeMain = CharTransfer_GetBlockSize(modeMain);
        sTaskManager->blockSizeSub = CharTransfer_GetBlockSize(modeSub);

        GX_SetOBJVRamModeChar(modeMain);
        GXS_SetOBJVRamModeChar(modeSub);

        int numBlocksMain = CalcBlockMaximum(template->sizeMain, sTaskManager->blockSizeMain);
        int numBlocksSub = CalcBlockMaximum(template->sizeSub, sTaskManager->blockSizeSub);

        InitTransferBuffers(numBlocksMain, numBlocksSub, template->heapID);
    }
}

void CharTransfer_Free(void)
{
    if (sTaskManager != NULL) {
        FreeBlockTransferBuffer(sTaskManager->bufMain);
        FreeBlockTransferBuffer(sTaskManager->bufSub);

        CharTransfer_ResetAllTasks();

        Heap_Free(sTaskManager->tasks);
        Heap_Free(sTaskManager);
        sTaskManager = NULL;
    }
}

void CharTransfer_ClearBuffers(void)
{
    sTaskManager->offsetMain = 0;
    sTaskManager->offsetSub = 0;

    ClearTransferBuffer(sTaskManager->bufMain);
    ClearTransferBuffer(sTaskManager->bufSub);
    UpdateVramCapacities();
}

void CharTransfer_ReserveVramRange(u32 offset, u32 size, NNS_G2D_VRAM_TYPE vramType)
{
    int fixedOffset, fixedSize;
    if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
        FixOffsetAndSize(sTaskManager->freeSizeMain, offset, size, &fixedOffset, &fixedSize);
        if (fixedSize > 0) {
            ReserveTransferRangeByOffsetAndSize(NNS_G2D_VRAM_TYPE_2DMAIN, fixedOffset, 0, fixedSize, 0);
        }
    } else {
        FixOffsetAndSize(sTaskManager->freeSizeSub, offset, size, &fixedOffset, &fixedSize);
        if (fixedSize > 0) {
            ReserveTransferRangeByOffsetAndSize(NNS_G2D_VRAM_TYPE_2DSUB, 0, fixedOffset, 0, fixedSize);
        }
    }
}

BOOL CharTransfer_Request(const CharTransferTaskTemplate *template)
{
    if (CharTransfer_HasTask(template->resourceID) == TRUE) {
        GF_ASSERT(FALSE);
    }

    CharTransferTask *task = FindNextFreeTask();
    if (task == NULL) {
        GF_ASSERT(FALSE);
        return FALSE;
    }

    if (InitTransferTaskFromTemplate(template, task) == FALSE) {
        return FALSE;
    }

    if (ReserveAndTransfer(task) == FALSE) {
        CharTransfer_ResetTask(task->resourceID);
        return FALSE;
    }

    sTaskManager->length++;
    return TRUE;
}

BOOL CharTransfer_RequestWithHardwareMappingType(const CharTransferTaskTemplate *template)
{
    if (CharTransfer_HasTask(template->resourceID) == TRUE) {
        GF_ASSERT(FALSE);
    }

    CharTransferTask *task = FindNextFreeTask();
    if (task == NULL) {
        GF_ASSERT(FALSE);
        return 0;
    }

    if (InitTransferTaskFromTemplate(template, task) == FALSE) {
        return FALSE;
    }

    task->useHardwareMappingType = TRUE;
    if (ReserveAndTransfer(task) == FALSE) {
        CharTransfer_ResetTask(task->resourceID);
        return FALSE;
    }

    sTaskManager->length++;
    return TRUE;
}

BOOL CharTransfer_HasTask(int resourceID)
{
    for (int i = 0; i < sTaskManager->capacity; i++) {
        if (sTaskManager->tasks[i].resourceID == resourceID) {
            return TRUE;
        }
    }

    return FALSE;
}

void CharTransfer_ReplaceCharData(int resourceID, NNSG2dCharacterData *data)
{
    GF_ASSERT(data);

    CharTransferTask *task = FindTransferTaskByResourceID(resourceID);
    GF_ASSERT(task);

    task->data = data;
    if (task->vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        VramTransfer_Request(NNS_GFD_DST_2D_OBJ_CHAR_MAIN, task->baseAddrMain, data->pRawData, data->szByte);
    }
    if (task->vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        VramTransfer_Request(NNS_GFD_DST_2D_OBJ_CHAR_SUB, task->baseAddrSub, data->pRawData, data->szByte);
    }
}

void CharTransfer_ResetTask(int resourceID)
{
    CharTransferTask *task;
    BOOL stillSearching = TRUE;

    do {
        task = FindTransferTaskByResourceID(resourceID);
        GF_ASSERT(task);

        if (task->state == CTT_VRAM_COPIED) {
            CharTransfer_DeleteTask(&task->imageProxy);
        } else {
            stillSearching = FALSE;
        }
    } while (stillSearching);

    if (task->state != CTT_INIT) {
        ResetTransferTask(task);
        sTaskManager->length--;
    }
}

void CharTransfer_ResetAllTasks(void)
{
    for (int i = 0; i < sTaskManager->capacity; i++) {
        if (sTaskManager->tasks[i].state != CTT_INIT) {
            ResetTransferTask(&sTaskManager->tasks[i]);
            sTaskManager->length--;
        }
    }
}

NNSG2dImageProxy *CharTransfer_GetImageProxy(int resourceID)
{
    CharTransferTask *task = FindTransferTaskByResourceID(resourceID);
    GF_ASSERT(task);

    if (task->state == CTT_INIT) {
        return NULL;
    }

    return &task->imageProxy;
}

NNSG2dImageProxy *CharTransfer_ResizeTaskRange(int resourceID, u32 size)
{
    CharTransferTask *task = FindTransferTaskByResourceID(resourceID);
    GF_ASSERT(task);

    if (task->state == CTT_INIT) {
        return NULL;
    }

    u32 offsetMain, offsetSub;
    u32 sizeMain, sizeSub;
    TryGetFreeTransferSpace(task->vramType, &offsetMain, &offsetSub, size, &sizeMain, &sizeSub);

    if (task->state == CTT_VRAM_READY) {
        return NULL;
    }

    task->state = CTT_VRAM_READY;
    UpdateBaseAddresses(task, offsetMain, offsetSub);

    task->hasRange = TRUE;
    task->regionSizeMain = sizeMain;
    task->regionSizeSub = sizeSub;

    LoadImageVramTransfer(task);
    ReserveTransferRangeByOffsetAndSize(task->vramType, offsetMain, offsetSub, sizeMain, sizeSub);
    return &task->imageProxy;
}

NNSG2dImageProxy *CharTransfer_CopyTask(const NNSG2dImageProxy *imageProxy)
{
    CharTransferTask *srcTask = FindTransferTaskByImageProxy(imageProxy);
    GF_ASSERT(srcTask);

    CharTransferTask *dstTask = FindNextFreeTask();
    GF_ASSERT(dstTask);

    if (srcTask->state != CTT_VRAM_READY) {
        return NULL;
    }

    *dstTask = *srcTask;
    dstTask->state = CTT_VRAM_COPIED;

    u32 size;
    if (dstTask->vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        size = dstTask->regionSizeMain;
    } else {
        size = dstTask->regionSizeSub;
    }

    u32 offsetMain, offsetSub;
    u32 sizeMain, sizeSub;
    TryGetFreeTransferSpace(dstTask->vramType, &offsetMain, &offsetSub, size, &sizeMain, &sizeSub);
    UpdateBaseAddresses(dstTask, offsetMain, offsetSub);

    dstTask->hasRange = TRUE;
    dstTask->regionSizeMain = sizeMain;
    dstTask->regionSizeSub = sizeSub;

    LoadImageVramTransfer(dstTask);
    ReserveTransferRangeByOffsetAndSize(dstTask->vramType, offsetMain, offsetSub, sizeMain, sizeSub);

    return &dstTask->imageProxy;
}

void CharTransfer_DeleteTask(const NNSG2dImageProxy *imageProxy)
{
    int i;
    for (i = 0; i < sTaskManager->capacity; i++) {
        if ((sTaskManager->tasks[i].state == CTT_VRAM_READY || sTaskManager->tasks[i].state == CTT_VRAM_COPIED)
            && &sTaskManager->tasks[i].imageProxy == imageProxy) {
            break;
        }
    }

    if (i >= sTaskManager->capacity) {
        return;
    }

    ClearTransferTaskRange(sTaskManager->tasks + i);
    if (sTaskManager->tasks[i].state == CTT_VRAM_READY) {
        sTaskManager->tasks[i].state = CTT_WAITING_FOR_VRAM;
    } else {
        sTaskManager->tasks[i].state = CTT_INIT;
        InitTransferTask(&sTaskManager->tasks[i]);
    }
}

BOOL CharTransfer_AllocRange(int size, BOOL atEnd, NNS_G2D_VRAM_TYPE vramType, CharTransferAllocation *allocation);

void CharTransfer_ClearRange(CharTransferAllocation *allocation);

void *CharTransfer_PopTaskManager(void);

void CharTransfer_PushTaskManager(void *manager);

void InitTransferTask(CharTransferTask *task);

BOOL InitTransferTaskFromTemplate(const CharTransferTaskTemplate *template, CharTransferTask *task);

CharTransferTask *FindTransferTaskByImageProxy(const NNSG2dImageProxy *search);

BOOL ReserveAndTransfer(CharTransferTask *task);

BOOL ReserveAndTransferFromHead(CharTransferTask *task);

BOOL ReserveAndTransferFromTail(CharTransferTask *task);

void ResetTransferTask(CharTransferTask *task);

CharTransferTask *FindTransferTaskByResourceID(int resourceID);

GXOBJVRamModeChar UpdateMappingTypeFromHardware(CharTransferTask *task, NNS_G2D_VRAM_TYPE vramType);

void SetBaseAddresses(CharTransferTask *task, u32 baseAddrMain, u32 baseAddrSub);

// NNS_G2D_VRAM_TYPE does not match against int here, for some reason.
BOOL TryGetFreeTransferSpace(int vramType, u32 *outOffsetMain, u32 *outOffsetSub, u32 size, u32 *outSizeMain, u32 *outSizeSub);

void UpdateBaseAddresses(CharTransferTask *task, u32 offsetMain, u32 offsetSub);

void ReserveTransferRangeByOffsetAndSize(NNS_G2D_VRAM_TYPE vramType, u32 offsetMain, u32 offsetSub, u32 sizeMain, u32 sizeSub);

void LoadImageMapping(CharTransferTask *task);

void LoadImageMappingForScreen(CharTransferTask *task, NNS_G2D_VRAM_TYPE vramType);

void LoadImageVramTransfer(CharTransferTask *task);

void LoadImageVramTransferForScreen(CharTransferTask *task, int vramType);

CharTransferTask *FindNextFreeTask(void);

void UpdateVramCapacities(void);

void ClearBothTransferBuffers(void);

void InitTransferBuffers(u32 numBlocksMain, u32 numBlocksSub, enum HeapID heapID);

void FreeBlockTransferBuffer(u8 *buf);

u32 GetNumBlocks(u8 *buf);

void ClearTransferBuffer(u8 *buf);

void ReserveTransferRange(u32 start, u32 count, u8 *buf);

u32 FindAvailableTransferRange(u32 size, u8 *buf);

void ClearTransferRange(u32 start, u32 count, u8 *buf);

void ClearTransferTaskRange(CharTransferTask *task);

int CharTransfer_GetBlockSize(GXOBJVRamModeChar vramMode);

int AlignToBlockSize(int size, int blockSize, BOOL rightAlign);

int CalcBlockMaximum(int size, int blockSize);

int CalcBlockOffset(int blockNum, int blockSize);

BOOL TryGetDestOffsets(u32 size, NNS_G2D_VRAM_TYPE vramType, u32 *outOffsetMain, u32 *outOffsetSub);

void ReserveVramSpace(u32 size, NNS_G2D_VRAM_TYPE vramType);

void CalcByteAndBitIndices(int val, u32 *top, u8 *bottom);

void FixOffsetAndSize(u32 base, u32 offset, u32 size, int *outOffset, int *outSize);
