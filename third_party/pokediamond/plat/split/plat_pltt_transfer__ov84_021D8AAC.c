#include "pltt_transfer.h"

#include "nitro/gx/g3.h"
#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"

#include "heap.h"
#include "vram_transfer.h"

#define NUM_VRAM_PALETTES     16
#define PLTT_RESOURCE_ID_NONE -1
#define PLTT_RANGE_SIZE       (PALETTE_SIZE_BYTES * NUM_VRAM_PALETTES)
#define PLTT_EXT_RANGE_SIZE   (PALETTE_SIZE_EXT_BYTES * NUM_VRAM_PALETTES)

typedef struct PlttTransferTask {
    NNSG2dPaletteData *data;
    NNS_G2D_VRAM_TYPE vramType;
    u32 numPalettes;
    u32 resourceID;
    NNSG2dImagePaletteProxy paletteProxy;
    u32 baseAddrMain;
    u32 baseAddrSub;
    u8 initialized;
} PlttTransferTask;

typedef struct PlttTransferTaskManager {
    PlttTransferTask *tasks;
    int capacity;
    int length;
    u32 offsetMain;
    u32 offsetSub;
    u32 extPlttOffsetMain;
    u32 extPlttOffsetSub;
    u32 extPlttVramSizeMain;
    u32 extPlttVramSizeSub;
    u16 vramTransferMain;
    u16 vramTransferSub;
} PlttTransferTaskManager;

static void InitTransferTask(PlttTransferTask *task);
static BOOL InitTransferTaskFromTemplate(const PlttTransferTaskTemplate *template, PlttTransferTask *task);
static void ResetTransferTask(PlttTransferTask *task);
static void LoadImagePalette(PlttTransferTask *task);
static BOOL ReserveAndTransferWholeRange(const PlttTransferTaskTemplate *unused, PlttTransferTask *task);
static BOOL ReserveAndTransferFreeSpace(const PlttTransferTaskTemplate *unused, PlttTransferTask *task);
static void ReserveTaskTransferRanges(PlttTransferTask *task);
static void ClearTaskTransferRanges(PlttTransferTask *task);
PlttTransferTask *FindTransferTask(int resourceID);
static PlttTransferTask *FindNextFreeTask(void);
static void UpdateVramCapacities(void);
static void UpdateTransferSize(PlttTransferTask *task);
static BOOL TryGetDestOffsets(PlttTransferTask *task, u32 offsetMain, u32 offsetSub, u32 sizeMain, u32 sizeSub);
static void ReserveVramSpace(PlttTransferTask *task, u32 *offsetMain, u32 *offsetSub);

static void ReserveTransferRange(u16 *range, int count, int start);
static void ClearTransferRange(u16 *range, int count, int start);
static int FindAvailableTransferSlot(u16 palette, int size);

static void ResetBothTransferRanges(PlttTransferTaskManager *task);

#if defined(SDK_PORT) || defined(NONMATCHING)
extern PlttTransferTaskManager *sTaskManager __asm__("dp_plat_pltt_transfer_sTaskManager");
#else
extern PlttTransferTaskManager *sTaskManager;
#endif

void PlttTransfer_Init(int capacity, enum HeapID heapID);

void PlttTransfer_MarkReservedSlots(u16 reservedMask, NNS_G2D_VRAM_TYPE vramType);

void PlttTransfer_Free(void);

void DummyFunc(void);

void PlttTransfer_Clear(void);

BOOL PlttTransfer_RequestWholeRange(const PlttTransferTaskTemplate *template);

BOOL PlttTransfer_RequestFreeSpace(const PlttTransferTaskTemplate *template);

void PlttTransfer_ReplacePlttData(int resourceID, NNSG2dPaletteData *data);

BOOL PlttTransfer_HasTask(int resourceID)
{
    return FindTransferTask(resourceID) != NULL;
}

void PlttTransfer_ResetTask(int resourceID);

void PlttTransfer_ResetAllTasks(void);

NNSG2dImagePaletteProxy *PlttTransfer_GetPaletteProxy(int resourceID);

NNSG2dImagePaletteProxy *PlttTransfer_ToggleExtPalette(int resourceID, NNSG2dImageProxy *imageProxy);

u32 PlttTransfer_GetPlttOffset(const NNSG2dImagePaletteProxy *paletteProxy, NNS_G2D_VRAM_TYPE vramType);

void ResetTransferTask(PlttTransferTask *task);

BOOL InitTransferTaskFromTemplate(const PlttTransferTaskTemplate *template, PlttTransferTask *task);

void InitTransferTask(PlttTransferTask *task);

BOOL ReserveAndTransferWholeRange(const PlttTransferTaskTemplate *unused, PlttTransferTask *task);

BOOL ReserveAndTransferFreeSpace(const PlttTransferTaskTemplate *unused, PlttTransferTask *task);

PlttTransferTask *FindTransferTask(int resourceID);

PlttTransferTask *FindNextFreeTask(void);

void UpdateVramCapacities(void);

void UpdateTransferSize(PlttTransferTask *task);

void LoadImagePalette(PlttTransferTask *task);

void ReserveTransferRange(u16 *range, int count, int start);

void ClearTransferRange(u16 *range, int count, int start);

int FindAvailableTransferSlot(u16 palette, int size);

void ResetBothTransferRanges(PlttTransferTaskManager *manager);

void ReserveTaskTransferRanges(PlttTransferTask *task);

void ClearTaskTransferRanges(PlttTransferTask *task);

BOOL TryGetDestOffsets(PlttTransferTask *task, u32 offsetMain, u32 offsetSub, u32 sizeMain, u32 sizeSub);

void ReserveVramSpace(PlttTransferTask *task, u32 *offsetMain, u32 *offsetSub);
