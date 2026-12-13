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

int CalcBlockMaximum(int size, int blockSize)
{
    return size / 32 / blockSize;
}

int CalcBlockOffset(int blockNum, int blockSize)
{
    return blockNum * blockSize * 32;
}

BOOL TryGetDestOffsets(u32 size, NNS_G2D_VRAM_TYPE vramType, u32 *outOffsetMain, u32 *outOffsetSub)
{
    BOOL result = TRUE;

    if (vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        if (sTaskManager->offsetMain + size > sTaskManager->freeSizeMain) {
            GF_ASSERT(FALSE);
            result = FALSE;
        } else {
            *outOffsetMain = sTaskManager->offsetMain;
        }
    }

    if (vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        if (sTaskManager->offsetSub + size > sTaskManager->freeSizeSub) {
            GF_ASSERT(FALSE);
            result = FALSE;
        } else {
            *outOffsetSub = sTaskManager->offsetSub;
        }
    }

    return result;
}

void ReserveVramSpace(u32 size, NNS_G2D_VRAM_TYPE vramType)
{
    if (vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        sTaskManager->offsetMain += size;
        sTaskManager->offsetMain = AlignToBlockSize(sTaskManager->offsetMain, sTaskManager->blockSizeMain, TRUE);
    }

    if (vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        sTaskManager->offsetSub += size;
        sTaskManager->offsetSub = AlignToBlockSize(sTaskManager->offsetSub, sTaskManager->blockSizeSub, TRUE);
    }
}

void CalcByteAndBitIndices(int val, u32 *top, u8 *bottom)
{
    *top = val >> 3;
    *bottom = val & 7;
}

void FixOffsetAndSize(u32 base, u32 offset, u32 size, int *outOffset, int *outSize)
{
    *outOffset = offset - base;
    if (*outOffset < 0) {
        *outSize = size + *outOffset;
        *outOffset = 0;
    } else {
        *outSize = size;
    }
}
