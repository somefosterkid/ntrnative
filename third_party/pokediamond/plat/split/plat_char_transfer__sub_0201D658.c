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

void CharTransfer_Init(const CharTransferTemplate *template);

void CharTransfer_InitWithVramModes(const CharTransferTemplate *template, GXOBJVRamModeChar modeMain, GXOBJVRamModeChar modeSub);

void CharTransfer_Free(void);

void CharTransfer_ClearBuffers(void);

void CharTransfer_ReserveVramRange(u32 offset, u32 size, NNS_G2D_VRAM_TYPE vramType);

BOOL CharTransfer_Request(const CharTransferTaskTemplate *template);

BOOL CharTransfer_RequestWithHardwareMappingType(const CharTransferTaskTemplate *template);

BOOL CharTransfer_HasTask(int resourceID);

void CharTransfer_ReplaceCharData(int resourceID, NNSG2dCharacterData *data);

void CharTransfer_ResetTask(int resourceID);

void CharTransfer_ResetAllTasks(void);

NNSG2dImageProxy *CharTransfer_GetImageProxy(int resourceID);

NNSG2dImageProxy *CharTransfer_ResizeTaskRange(int resourceID, u32 size);

NNSG2dImageProxy *CharTransfer_CopyTask(const NNSG2dImageProxy *imageProxy);

void CharTransfer_DeleteTask(const NNSG2dImageProxy *imageProxy);

BOOL CharTransfer_AllocRange(int size, BOOL atEnd, NNS_G2D_VRAM_TYPE vramType, CharTransferAllocation *allocation);

void CharTransfer_ClearRange(CharTransferAllocation *allocation);

void *CharTransfer_PopTaskManager(void)
{
    GF_ASSERT(sTaskManager);

    void *manager = sTaskManager;
    sTaskManager = NULL;
    return manager;
}

void CharTransfer_PushTaskManager(void *manager)
{
    GF_ASSERT(sTaskManager == NULL);
    sTaskManager = manager;
}

void InitTransferTask(CharTransferTask *task)
{
    task->data = NULL;
    task->vramType = 0;
    task->done = FALSE;
    task->resourceID = CHAR_RESOURCE_ID_NONE;
    task->baseAddrMain = 0;
    task->baseAddrSub = 0;
    task->state = CTT_INIT;
    task->useHardwareMappingType = FALSE;

    NNS_G2dInitImageProxy(&task->imageProxy);
}

BOOL InitTransferTaskFromTemplate(const CharTransferTaskTemplate *template, CharTransferTask *task)
{
    task->data = template->data;
    task->resourceID = template->resourceID;
    task->vramType = template->vramType;
    task->done = task->data->characterFmt >> CHAR_TRANSFER_SHIFT;
    task->atEnd = template->atEnd;
    task->hasRange = FALSE;
    task->regionSizeMain = 0;
    task->regionSizeSub = 0;

    return TRUE;
}

CharTransferTask *FindTransferTaskByImageProxy(const NNSG2dImageProxy *search)
{
    int i;
    for (i = 0; i < sTaskManager->capacity; i++) {
        if (sTaskManager->tasks[i].state != CTT_INIT
            && &sTaskManager->tasks[i].imageProxy == search) {
            break;
        }
    }

    if (i >= sTaskManager->capacity) {
        return NULL;
    }

    return sTaskManager->tasks + i;
}

BOOL ReserveAndTransfer(CharTransferTask *task)
{
    BOOL result = TRUE;

    if (task->done) {
        task->state = CTT_WAITING_FOR_VRAM;
    } else {
        task->state = CTT_IN_PROGRESS;
        if (task->atEnd == FALSE) {
            result = ReserveAndTransferFromHead(task);
        } else {
            result = ReserveAndTransferFromTail(task);
        }
    }

    return result;
}

BOOL ReserveAndTransferFromHead(CharTransferTask *task)
{
    u32 offsetMain, offsetSub;

    BOOL result = TryGetDestOffsets(task->data->szByte, task->vramType, &offsetMain, &offsetSub);
    if (result) {
        SetBaseAddresses(task, offsetMain, offsetSub);
        ReserveVramSpace(task->data->szByte, task->vramType);
    }

    return result;
}

BOOL ReserveAndTransferFromTail(CharTransferTask *task)
{
    u32 offsetMain, offsetSub;
    u32 sizeMain, sizeSub;

    if (TryGetFreeTransferSpace(task->vramType, &offsetMain, &offsetSub, task->data->szByte, &sizeMain, &sizeSub) == FALSE) {
        return FALSE;
    }

    UpdateBaseAddresses(task, offsetMain, offsetSub);
    task->hasRange = TRUE;
    task->regionSizeMain = sizeMain;
    task->regionSizeSub = sizeSub;

    LoadImageMapping(task);
    ReserveTransferRangeByOffsetAndSize(task->vramType, offsetMain, offsetSub, sizeMain, sizeSub);

    return TRUE;
}

void ResetTransferTask(CharTransferTask *task)
{
    if (task->hasRange) {
        ClearTransferTaskRange(task);
    }

    InitTransferTask(task);
}

CharTransferTask *FindTransferTaskByResourceID(int resourceID)
{
    for (int i = 0; i < sTaskManager->capacity; i++) {
        if (sTaskManager->tasks[i].resourceID == resourceID) {
            return &sTaskManager->tasks[i];
        }
    }

    return NULL;
}

GXOBJVRamModeChar UpdateMappingTypeFromHardware(CharTransferTask *task, NNS_G2D_VRAM_TYPE vramType)
{
    if (vramType == NNS_G2D_VRAM_TYPE_2DMAIN) {
        task->data->mappingType = GX_GetOBJVRamModeChar();
    } else {
        task->data->mappingType = GXS_GetOBJVRamModeChar();
    }

    return task->data->mappingType;
}

void SetBaseAddresses(CharTransferTask *task, u32 baseAddrMain, u32 baseAddrSub)
{
    task->baseAddrMain = baseAddrMain;
    task->baseAddrSub = baseAddrSub;

    if (!task->done) {
        LoadImageMapping(task);
    }
}

// NNS_G2D_VRAM_TYPE does not match against int here, for some reason.
BOOL TryGetFreeTransferSpace(int vramType, u32 *outOffsetMain, u32 *outOffsetSub, u32 size, u32 *outSizeMain, u32 *outSizeSub)
{
    if (vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        *outSizeMain = AlignToBlockSize(size, sTaskManager->blockSizeMain, TRUE);
        u32 blockMax = CalcBlockMaximum(*outSizeMain, sTaskManager->blockSizeMain);
        *outOffsetMain = FindAvailableTransferRange(blockMax, sTaskManager->bufMain);

        if (*outOffsetMain == -1) {
            GF_ASSERT(FALSE);
            return FALSE;
        }

        *outOffsetMain = CalcBlockOffset(*outOffsetMain, sTaskManager->blockSizeMain);
    }

    if (vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        *outSizeSub = AlignToBlockSize(size, sTaskManager->blockSizeSub, TRUE);
        u32 blockMax = CalcBlockMaximum(*outSizeSub, sTaskManager->blockSizeSub);
        *outOffsetSub = FindAvailableTransferRange(blockMax, sTaskManager->bufSub);

        if (*outOffsetSub == -1) {
            GF_ASSERT(FALSE);
            return FALSE;
        }

        *outOffsetSub = CalcBlockOffset(*outOffsetSub, sTaskManager->blockSizeSub);
    }

    return TRUE;
}

void UpdateBaseAddresses(CharTransferTask *task, u32 offsetMain, u32 offsetSub)
{
    if (task->vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        task->baseAddrMain = offsetMain + sTaskManager->freeSizeMain;
    }

    if (task->vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        task->baseAddrSub = offsetSub + sTaskManager->freeSizeSub;
    }
}

void ReserveTransferRangeByOffsetAndSize(NNS_G2D_VRAM_TYPE vramType, u32 offsetMain, u32 offsetSub, u32 sizeMain, u32 sizeSub)
{
    if (vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        int count = CalcBlockMaximum(sizeMain, sTaskManager->blockSizeMain);
        int start = CalcBlockMaximum(offsetMain, sTaskManager->blockSizeMain);
        ReserveTransferRange(start, count, sTaskManager->bufMain);
    }

    if (vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        int count = CalcBlockMaximum(sizeSub, sTaskManager->blockSizeSub);
        int start = CalcBlockMaximum(offsetSub, sTaskManager->blockSizeSub);
        ReserveTransferRange(start, count, sTaskManager->bufSub);
    }
}

void LoadImageMapping(CharTransferTask *task)
{
    NNS_G2dInitImageProxy(&task->imageProxy);

    if (task->vramType != NNS_G2D_VRAM_TYPE_2DBOTH) {
        LoadImageMappingForScreen(task, task->vramType);
    } else {
        LoadImageMappingForScreen(task, NNS_G2D_VRAM_TYPE_2DMAIN);
        LoadImageMappingForScreen(task, NNS_G2D_VRAM_TYPE_2DSUB);
    }
}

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
