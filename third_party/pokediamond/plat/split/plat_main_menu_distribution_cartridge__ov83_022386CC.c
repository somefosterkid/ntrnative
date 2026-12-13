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

void DistributionCartridge_UseHeap(enum HeapID heapID);

void *DistributionCartridge_Alloc(u32 size);

inline u32 FlipEndianness(u32 val)
{
    return ((val >> 0) & 255) << 24 | ((val >> 8) & 255) << 16 | ((val >> 16) & 255) << 8 | ((val >> 24) & 255) << 0;
}

BOOL VerifyCartridgeAuthenticity(void);

BOOL CheckGBASlotHasDistributionCartridge(void)
{
    CTRDG_Init();

    if (CTRDG_IsAgbCartridge() == FALSE) {
        return FALSE;
    }

    if (CTRDG_GetAgbMakerCode() != NINTENDO_MAKER_CODE) {
        return FALSE;
    }

    if (VerifyCartridgeAuthenticity() == FALSE) {
        return FALSE;
    }

    return TRUE;
}

int DistributionCartridge_ReadLength(void)
{
    u32 length;

    if (CheckGBASlotHasDistributionCartridge() == FALSE) {
        return 0;
    }

    CTRDG_Enable(TRUE);
    CTRDG_Read32(DIST_CTRDG_LENGTH_PTR, &length);
    CTRDG_Enable(FALSE);

    return length;
}

BOOL DistributionCartridge_ReadData(void *dest, int size)
{
    BOOL success;

    if (CheckGBASlotHasDistributionCartridge() == FALSE) {
        return FALSE;
    }

    if (size == 0) {
        size = DistributionCartridge_ReadLength();
    }

    CTRDG_Enable(TRUE);
    success = CTRDG_CpuCopy16(DIST_CTRDG_EVENT_DATA_PTR, dest, size);
    CTRDG_Enable(FALSE);

    if (CTRDG_IsExisting() == FALSE) {
        return FALSE;
    }

    return success;
}
