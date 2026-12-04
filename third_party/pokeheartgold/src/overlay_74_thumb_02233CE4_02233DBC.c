#include "global.h"

u16 ov74_02233A88(u8 *, u16);

u16 ov74_02233ACC(int);

void *ov74_02233B04(s32);

u32 ov74_02233E50(CTRDGTaskInfo *);

#include "pm_agb_save.h"

extern void *sPmAgbCartridgeSpec;

void ov74_02233DBC(s16 arg0);

void ov74_02233DBC(s16 arg0) {
    u32 size;
    PmAgbSector *sector;

    sector = (PmAgbSector *)ov74_0223D33C.buffer;
    ov74_0223D33C.writeStatus = 1;
    MIi_CpuClear32(0U, sector, sizeof(PmAgbSector));
    size = ov74_02233ACC(arg0);
    MIi_CpuCopy32(ov74_02233B04(arg0), sector->data, size);
    sector->counter = ov74_0223D33C.counter;
    sector->sectorID = arg0;
    sector->signature = 0x08012025;
    sector->checksum = ov74_02233A88(sector->data, ov74_02233ACC(arg0));
#if defined(SDK_PORT) || defined(NONMATCHING)
    CTRDG_WriteAndVerifyAgbFlashAsync((u16) (u8) (((s32) (arg0 + ov74_0223D33C.firstSector + 1) % 14) + (0xE * sPmAgbCartridgeBank)), sector->data, 4U, ov74_02233E50);
#else
    CTRDG_WriteAndVerifyAgbFlashAsync((u16) (u8) (((s32) (arg0 + ov74_0223D33C.firstSector + 1) % 14) + (0xE * *(s32 *)((u8 *)(&sPmAgbCartridgeSpec) + 4))), sector->data, 4U, ov74_02233E50);
#endif
}
