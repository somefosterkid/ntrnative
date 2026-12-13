#include "pch/global_pch.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "fx_util.h"
#include "heap.h"
#include "narc.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#include "notwin/ov05_bdhc.h"

BOOL sub_0201C878(VecFx32 point, VecFx32 trianglePoint0, VecFx32 trianglePoint1, VecFx32 trianglePoint2);

void BDHC_InitCandidateObjectHeightsArray(BDHCCandidateObjectHeight *candidateObjectHeights);
void ov05_021F4184(NARC *narc, BDHC *bdhc);
void BDHC_LoadPoints(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void BDHC_LoadNormals(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void ov05_021F41BC(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void BDHC_LoadPlates(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void BDHC_LoadStrips(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);
void ov05_021F41F0(NARC *narc, BDHC *bdhc, const BDHCHeader *bdhcHeader);

void BDHC_GetPointsFromPlate(const BDHC *bdhc, u16 plateIndex, VecFx32 *platePoints);

void BDHC_GetNormalFromPlate(const BDHC *bdhc, u16 plateIndex, VecFx32 *normal);

BOOL BDHC_FindStripIndexByScanline(const BDHCStrip *strips, const u16 stripsCount, const fx32 scanline, u16 *stripIndex);

BOOL CalculateObjectHeight(const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, const BDHC *bdhc, fx32 *newObjectHeight);

void BDHC_LoadHeader(NARC *narc, BDHCHeader *bdhcHeader);

#define BDHC_ALIGN_OFFSET(offset)    \
    {                                \
        u8 rem = (offset) % 4;       \
        if (rem) {                   \
            (offset) += rem;         \
        }                            \
    }

void BDHC_PrepareBuffers(const BDHCHeader *bdhcHeader, BDHC *bdhc, void **buffer);

void BDHC_LazyLoadTask(SysTask *sysTask, void *sysTaskParam);

void BDHC_Load(NARC *narc, const int bdhcSize, BDHC *bdhc, u8 *buffer)
{
    BDHCHeader *bdhcHeader = Heap_AllocAtEnd(HEAP_ID_FIELD1, sizeof(BDHCHeader));

    BDHC_LoadHeader(narc, bdhcHeader);
    BDHC_PrepareBuffers(bdhcHeader, bdhc, (void **)&buffer);

    ov05_021F4184(narc, bdhc);
    BDHC_LoadPoints(narc, bdhc, bdhcHeader);
    BDHC_LoadNormals(narc, bdhc, bdhcHeader);
    ov05_021F41BC(narc, bdhc, bdhcHeader);
    BDHC_LoadPlates(narc, bdhc, bdhcHeader);
    BDHC_LoadStrips(narc, bdhc, bdhcHeader);
    ov05_021F41F0(narc, bdhc, bdhcHeader);

    Heap_Free(bdhcHeader);
    bdhc->loaded = TRUE;
}

void BDHC_KillLoad(SysTask *sysTask);
