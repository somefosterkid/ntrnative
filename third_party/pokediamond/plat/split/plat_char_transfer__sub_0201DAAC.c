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

CharTransferTask *FindNextFreeTask(void)
{
    for (int i = 0; i < sTaskManager->capacity; i++) {
        if (sTaskManager->tasks[i].state == CTT_INIT) {
            return &sTaskManager->tasks[i];
        }
    }

    return NULL;
}

void UpdateVramCapacities(void)
{
    switch (GX_GetBankForOBJ()) {
    case GX_VRAM_OBJ_NONE:
        sTaskManager->vramSizeMain = 0;
        break;
    case GX_VRAM_OBJ_16_F:
    case GX_VRAM_OBJ_16_G:
        sTaskManager->vramSizeMain = 16 * 1024;
        break;
    case GX_VRAM_OBJ_32_FG:
        sTaskManager->vramSizeMain = 32 * 1024;
        break;
    case GX_VRAM_OBJ_64_E:
        sTaskManager->vramSizeMain = 64 * 1024;
        break;
    case GX_VRAM_OBJ_80_EF:
    case GX_VRAM_OBJ_80_EG:
        sTaskManager->vramSizeMain = 80 * 1024;
        break;
    case GX_VRAM_OBJ_96_EFG:
        sTaskManager->vramSizeMain = 96 * 1024;
        break;
    case GX_VRAM_OBJ_128_A:
    case GX_VRAM_OBJ_128_B:
        sTaskManager->vramSizeMain = 128 * 1024;
        break;
    case GX_VRAM_OBJ_256_AB:
        sTaskManager->vramSizeMain = 256 * 1024;
        break;
    default:
        sTaskManager->vramSizeMain = 0;
        break;
    }

    switch (GX_GetBankForSubOBJ()) {
    case GX_VRAM_SUB_OBJ_NONE:
        sTaskManager->vramSizeSub = 0;
        break;
    case GX_VRAM_SUB_OBJ_16_I:
        sTaskManager->vramSizeSub = 16 * 1024;
        break;
    case GX_VRAM_SUB_OBJ_128_D:
        sTaskManager->vramSizeSub = 128 * 1024;
        break;
    default:
        sTaskManager->vramSizeSub = 0;
        break;
    }

    int toReserve = CalcBlockOffset(sTaskManager->numBlocksMain, sTaskManager->blockSizeMain);
    sTaskManager->freeSizeMain = sTaskManager->vramSizeMain - toReserve;
    toReserve = CalcBlockOffset(sTaskManager->numBlocksSub, sTaskManager->blockSizeSub);
    sTaskManager->freeSizeSub = sTaskManager->vramSizeSub - toReserve;

    GF_ASSERT(sTaskManager->freeSizeMain >= 0 && sTaskManager->freeSizeSub >= 0);
    GF_ASSERT(sTaskManager->freeSizeMain >= 0 && sTaskManager->freeSizeSub >= 0);
}

void ClearBothTransferBuffers(void)
{
    ClearTransferBuffer(sTaskManager->bufMain);
    ClearTransferBuffer(sTaskManager->bufSub);
}

void InitTransferBuffers(u32 numBlocksMain, u32 numBlocksSub, enum HeapID heapID)
{
    sTaskManager->numBlocksMain = numBlocksMain;
    sTaskManager->numBlocksSub = numBlocksSub;

    if (sTaskManager->bufMain != NULL) {
        Heap_Free(sTaskManager->bufMain);
    }

    if (sTaskManager->bufSub != NULL) {
        Heap_Free(sTaskManager->bufSub);
    }

    if (sTaskManager->numBlocksMain != 0) {
        sTaskManager->bufMain = Heap_Alloc(heapID, numBlocksMain / 8);
    }

    if (sTaskManager->numBlocksSub != 0) {
        sTaskManager->bufSub = Heap_Alloc(heapID, numBlocksSub / 8);
    }

    ClearBothTransferBuffers();
}

void FreeBlockTransferBuffer(u8 *buf)
{
    if (buf != NULL) {
        if (buf == sTaskManager->bufMain) {
            sTaskManager->numBlocksMain = 0;
            Heap_Free(buf);
        } else {
            sTaskManager->numBlocksSub = 0;
            Heap_Free(buf);
        }
        buf = NULL;
    }
}

u32 GetNumBlocks(u8 *buf)
{
    if (buf == sTaskManager->bufMain) {
        return sTaskManager->numBlocksMain;
    }

    return sTaskManager->numBlocksSub;
}

void ClearTransferBuffer(u8 *buf)
{
    if (buf != NULL) {
        memset(buf, 0, GetNumBlocks(buf) / 8);
    }
}

void ReserveTransferRange(u32 start, u32 count, u8 *buf)
{
    if (buf == NULL) {
        return;
    }

    u32 max = GetNumBlocks(buf);
    u32 end = start + count;
    for (int i = start; i < end; i++) {
        if (i >= max) {
            break;
        }

        u32 byte;
        u8 bit;
        CalcByteAndBitIndices(i, &byte, &bit);
        GF_ASSERT((buf[byte] & (1 << bit)) == 0);

        u8 mask = (1 << bit);
        buf[byte] |= mask;
    }
}

u32 FindAvailableTransferRange(u32 size, u8 *buf)
{
    int i, j;
    u32 max;

    if (buf != NULL) {
        max = GetNumBlocks(buf);

        for (i = 0; i < max; i++) {
            u32 byte;
            u8 bit, mask;
            CalcByteAndBitIndices(i, &byte, &bit);

            mask = (1 << bit);
            j = 0;

            while ((buf[byte] & mask) == 0 && j <= size) {
                int count = i + j;
                CalcByteAndBitIndices(count, &byte, &bit);

                mask = (1 << bit);
                if (count >= max) {
                    return -1;
                }

                j++;
            }

            if (j > size) {
                return i;
            }

            i += j;
        }
    }

    return -1;
}

void ClearTransferRange(u32 start, u32 count, u8 *buf)
{
    if (buf == NULL) {
        return;
    }

    u32 end = start + count;
    for (int i = start; i < end; i++) {
        u32 byte;
        u8 bit;
        CalcByteAndBitIndices(i, &byte, &bit);

        GF_ASSERT(buf[byte] & (1 << bit));

        u8 mask = (1 << bit) ^ 0xFF;
        buf[byte] &= mask;
    }
}

void ClearTransferTaskRange(CharTransferTask *task)
{
    if (task->vramType & NNS_G2D_VRAM_TYPE_2DMAIN) {
        u32 location = NNS_G2dGetImageLocation(&task->imageProxy, NNS_G2D_VRAM_TYPE_2DMAIN);
        u32 start = CalcBlockMaximum(location - sTaskManager->freeSizeMain, sTaskManager->blockSizeMain);
        u32 count = CalcBlockMaximum(task->regionSizeMain, sTaskManager->blockSizeMain);
        ClearTransferRange(start, count, sTaskManager->bufMain);
    }

    if (task->vramType & NNS_G2D_VRAM_TYPE_2DSUB) {
        u32 location = NNS_G2dGetImageLocation(&task->imageProxy, NNS_G2D_VRAM_TYPE_2DSUB);
        u32 start = CalcBlockMaximum(location - sTaskManager->freeSizeSub, sTaskManager->blockSizeSub);
        u32 count = CalcBlockMaximum(task->regionSizeSub, sTaskManager->blockSizeSub);
        ClearTransferRange(start, count, sTaskManager->bufSub);
    }

    task->hasRange = FALSE;
}

int CharTransfer_GetBlockSize(GXOBJVRamModeChar vramMode)
{
    switch (vramMode) {
    case GX_OBJVRAMMODE_CHAR_1D_32K:
        return 1;
    case GX_OBJVRAMMODE_CHAR_1D_64K:
        return 2;
    case GX_OBJVRAMMODE_CHAR_1D_128K:
        return 4;
    case GX_OBJVRAMMODE_CHAR_1D_256K:
        return 8;
    default:
        return 1;
    }
}

int AlignToBlockSize(int size, int blockSize, BOOL rightAlign);

int CalcBlockMaximum(int size, int blockSize);

int CalcBlockOffset(int blockNum, int blockSize);

BOOL TryGetDestOffsets(u32 size, NNS_G2D_VRAM_TYPE vramType, u32 *outOffsetMain, u32 *outOffsetSub);

void ReserveVramSpace(u32 size, NNS_G2D_VRAM_TYPE vramType);

void CalcByteAndBitIndices(int val, u32 *top, u8 *bottom);

void FixOffsetAndSize(u32 base, u32 offset, u32 size, int *outOffset, int *outSize);
