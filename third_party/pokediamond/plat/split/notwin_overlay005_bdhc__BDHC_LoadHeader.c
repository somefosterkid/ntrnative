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

void BDHC_LoadHeader(NARC *narc, BDHCHeader *bdhcHeader)
{
    u16 dummy[4];

    MI_CpuClear32(bdhcHeader, sizeof(BDHCHeader));

    NARC_ReadFile(narc, 8, dummy);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 2, &bdhcHeader->pointsCount);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 2, &bdhcHeader->normalsCount);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 2, &bdhcHeader->platesCount);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 2, &bdhcHeader->gridCellsCount);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 2, &bdhcHeader->stripsCount);
    NARC_ReadFile(narc, 2, dummy);
    NARC_ReadFile(narc, 4, &bdhcHeader->stripsSize);
    NARC_ReadFile(narc, 4, &bdhcHeader->accessListSize);
}

#define BDHC_ALIGN_OFFSET(offset)    \
    {                                \
        u8 rem = (offset) % 4;       \
        if (rem) {                   \
            (offset) += rem;         \
        }                            \
    }

void BDHC_PrepareBuffers(const BDHCHeader *bdhcHeader, BDHC *bdhc, void **buffer)
{
    int offset = 0;

    bdhc->points = *buffer;
    offset += sizeof(VecFx32) * bdhcHeader->pointsCount;
    BDHC_ALIGN_OFFSET(offset);

    bdhc->normals = (void *)((u8 *)*buffer + offset);
    offset += sizeof(VecFx32) * bdhcHeader->normalsCount;
    BDHC_ALIGN_OFFSET(offset);

    bdhc->plates = (void *)((u8 *)*buffer + offset);
    offset += sizeof(BDHCPlate) * bdhcHeader->platesCount;
    BDHC_ALIGN_OFFSET(offset);

    bdhc->grid = (void *)((u8 *)*buffer + offset);
    offset += sizeof(BDHCGrid);
    BDHC_ALIGN_OFFSET(offset);

    bdhc->gridCells = (void *)((u8 *)*buffer + offset);
    offset += sizeof(BDHCGridCell) * bdhcHeader->gridCellsCount;
    BDHC_ALIGN_OFFSET(offset);

    bdhc->strips = (void *)((u8 *)*buffer + offset);
    offset += bdhcHeader->stripsSize;
    BDHC_ALIGN_OFFSET(offset);

    bdhc->accessList = (void *)((u8 *)*buffer + offset);
    offset += bdhcHeader->accessListSize;
    BDHC_ALIGN_OFFSET(offset);

    GF_ASSERT(offset <= BDHC_BUFFER_SIZE);
}

void BDHC_LazyLoadTask(SysTask *sysTask, void *sysTaskParam);

void BDHC_Load(NARC *narc, const int bdhcSize, BDHC *bdhc, u8 *buffer);

void BDHC_KillLoad(SysTask *sysTask);
