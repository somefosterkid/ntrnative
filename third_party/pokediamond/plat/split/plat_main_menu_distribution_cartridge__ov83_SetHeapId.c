#include "main_menu/distribution_cartridge.h"

#include <crypto.h>
#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "heap.h"

#define DIST_CTRDG_SIGNATURE_PTR     (void *)0x8020000
#define DIST_CTRDG_DATA_PTR          (void *)0x8100000
#define DIST_CTRDG_LENGTH_PTR        DIST_CTRDG_DATA_PTR
#define DIST_CTRDG_EVENT_DATA_OFFSET 0x100
#define DIST_CTRDG_EVENT_DATA_PTR    DIST_CTRDG_DATA_PTR + DIST_CTRDG_EVENT_DATA_OFFSET

#define DIST_CTRDG_DATA_LENGTH      1192
#define DIST_CTRDG_SIGNATURE_LENGTH 128

#define NINTENDO_MAKER_CODE 0x3130 // ASCII characters "01", as a little-endian 16-bit integer

extern u32 sDistributionCartridgeGameCodes[21];

// clang-format off
extern const u8 sSignaturePubKey[128];
// clang-format on

extern u32 sHeapID;

void DistributionCartridge_UseHeap(enum HeapID heapID)
{
    sHeapID = heapID;
}

void *DistributionCartridge_Alloc(u32 size)
{
    return Heap_Alloc(sHeapID, size);
}

inline u32 FlipEndianness(u32 val)
{
    return ((val >> 0) & 255) << 24 | ((val >> 8) & 255) << 16 | ((val >> 16) & 255) << 8 | ((val >> 24) & 255) << 0;
}

BOOL VerifyCartridgeAuthenticity(void);

BOOL CheckGBASlotHasDistributionCartridge(void);

int DistributionCartridge_ReadLength(void);

BOOL DistributionCartridge_ReadData(void *dest, int size);
