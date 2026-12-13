#include "billboard_vram_transfer.h"

#include "ascii_util.h"
#include "billboard.h"
#include "heap.h"
#include "vram_transfer.h"

void RequestBillboardVRAMTransfer(BillboardVRAMTransfer *transfer, const u16 index);
void *GetBillboardTextureVRAMBuffer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndex);
void *GetBillboardPlttVRAMBuffer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndex);
void ResetBillboardVRAMTransfer(BillboardVRAMTransfer *transfer);
void RequestBillboardTextureVRAMTransfer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndexes);
void RequestBillboardPlttVRAMTransfer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndexes);

BillboardListVRAMTransfer *BillboardListVRAMTransfer_New(int maxElements, enum HeapID heapID);

void BillboardListVRAMTransfer_Free(BillboardListVRAMTransfer *listTransfer);

BillboardVRAMTransfer *BillboardListVRAMTransfer_NewBillboardTransfer(BillboardListVRAMTransfer *listTransfer, const BillboardGfxSequence *gfxSequence, const NNSG3dResTex *texture, NNSGfdTexKey texKey, NNSGfdPlttKey plttKey, const fx32 index);

void BillboardVRAMTransfer_Reset(BillboardVRAMTransfer *transfer);

void BillboardListVRAMTransfer_ResetAll(BillboardListVRAMTransfer *listTransfer);

void BillboardVRAMTransfer_Request(BillboardVRAMTransfer *transfer, const fx32 indexFx32);

void ResetBillboardVRAMTransfer(BillboardVRAMTransfer *transfer);

void RequestBillboardVRAMTransfer(BillboardVRAMTransfer *transfer, const u16 index);

void RequestBillboardTextureVRAMTransfer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndexes);

void RequestBillboardPlttVRAMTransfer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndexes);

void *GetBillboardTextureVRAMBuffer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndex);

void *GetBillboardPlttVRAMBuffer(BillboardVRAMTransfer *transfer, const BillboardTexPlttIndex *texPlttIndex);

void *GetTextureDataVRAMBuffer(NNSG3dResTex *texture, const u8 index);

void *GetPlttDataVRAMBuffer(NNSG3dResTex *texture, const u8 index);

void *GetTextureDataBuffer(NNSG3dResTex *texture, const NNSG3dResDictTexData *textureData);

void *GetTextureDataBufferFromResourceName(NNSG3dResTex *texture, const char *name);

int CalcTextureDataSize(NNSG3dResTex *texture, const NNSG3dResDictTexData *textureData);

int CalcTextureDataSizeFromResourceName(NNSG3dResTex *texture, const char *name);


void *GetTextureDataVRAMBuffer(NNSG3dResTex *texture, const u8 index)
{
    NNSG3dResDictEntryHeader *header = (NNSG3dResDictEntryHeader *)((u8 *)&texture->dict + texture->dict.ofsEntry);
    const NNSG3dResDictTexData *textureData = (const NNSG3dResDictTexData *)(&header->data[0] + header->sizeUnit * index);

    if (textureData == NULL) {
        return NULL;
    }

    u32 address = (textureData->texImageParam & NNS_G3D_TEXIMAGE_PARAM_TEX_ADDR_MASK) + texture->texInfo.vramKey;
    return (void *)((u8 *)texture + texture->texInfo.ofsTex + (address << 3));
}
