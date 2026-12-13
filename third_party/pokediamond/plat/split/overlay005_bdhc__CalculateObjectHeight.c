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

BOOL CalculateObjectHeight(const fx32 objectHeight, const fx32 objectX, const fx32 objectZ, const BDHC *bdhc, fx32 *newObjectHeight)
{
    u16 i, plateIndex;
    u16 stripIndex;
    VecFx32 platePoints[3];
    VecFx32 objectPosition;
    VecFx32 normal;
    BDHCCandidateObjectHeight newObjectHeightCandidates[BDHC_NEW_OBJECT_HEIGHT_CANDIDATES_ARRAY_SIZE];

    if (bdhc->loaded == FALSE) {
        return FALSE;
    }

    int newObjectHeightCandidateCount = 0;
    objectPosition.x = objectX;
    objectPosition.y = 0;
    objectPosition.z = objectZ;

    BDHC_InitCandidateObjectHeightsArray(newObjectHeightCandidates);

    fx32 gridX = objectX - bdhc->grid->originX;
    if (gridX < 0) {
        gridX = 0;
    }

    fx32 gridZ = objectZ - bdhc->grid->originZ;
    if (gridZ < 0) {
        gridZ = 0;
    }

    u32 column = FX_Div(gridX, bdhc->grid->cellWidth) >> FX32_SHIFT;
    if (column >= bdhc->grid->width) {
        column = bdhc->grid->width - 1;
    }

    u32 row = FX_Div(gridZ, bdhc->grid->cellDepth) >> FX32_SHIFT;
    if (row >= bdhc->grid->height) {
        row = bdhc->grid->height - 1;
    }

    u32 cellIndex = column + row * bdhc->grid->height;
    u16 stripsCount = bdhc->gridCells[cellIndex].stripsCount;
    const u16 *strips = &bdhc->strips[bdhc->gridCells[cellIndex].firstStripIndex * BDHC_STRIP_HALFWORDS];

    if (BDHC_FindStripIndexByScanline((const BDHCStrip *)strips, stripsCount, objectPosition.z, &stripIndex) == FALSE) {
        return FALSE;
    }

    u16 accessListElementCount = strips[stripIndex * BDHC_STRIP_HALFWORDS];
    u32 accessListStartIndex = (strips[stripIndex * BDHC_STRIP_HALFWORDS + 4] << 16) | strips[stripIndex * BDHC_STRIP_HALFWORDS + 3];

    for (i = 0; i < accessListElementCount; i++) {
        plateIndex = bdhc->accessList[accessListStartIndex + i];
        BDHC_GetPointsFromPlate(bdhc, plateIndex, platePoints);
        platePoints[0].y = 0;
        platePoints[1].y = 0;
        platePoints[2].y = 0;

        if (sub_0201C878(objectPosition, platePoints[0], platePoints[1], platePoints[2]) == TRUE) {
            BDHC_GetNormalFromPlate(bdhc, plateIndex, &normal);

            fx32 calculatedObjectHeight = -(bdhc->plates[plateIndex].constant + (FX_Mul(normal.x, objectPosition.x) + FX_Mul(normal.z, objectPosition.z)));
            calculatedObjectHeight = FX_Div(calculatedObjectHeight, normal.y);

            newObjectHeightCandidates[newObjectHeightCandidateCount].val = calculatedObjectHeight;
            newObjectHeightCandidateCount++;

            if (newObjectHeightCandidateCount >= BDHC_NEW_OBJECT_HEIGHT_CANDIDATES_ARRAY_SIZE) {
                break;
            }
        }
    }

    if (newObjectHeightCandidateCount > 1) {
        plateIndex = 0;
        fx32 minObjectHeightDiff = FX_Max(objectHeight, newObjectHeightCandidates[0].val) - FX_Min(objectHeight, newObjectHeightCandidates[0].val);

        for (i = 1; i < newObjectHeightCandidateCount; i++) {
            fx32 objectHeightDiff = FX_Max(objectHeight, newObjectHeightCandidates[i].val) - FX_Min(objectHeight, newObjectHeightCandidates[i].val);

            if (minObjectHeightDiff > objectHeightDiff) {
                minObjectHeightDiff = objectHeightDiff;
                plateIndex = i;
            }
        }

        *newObjectHeight = newObjectHeightCandidates[plateIndex].val;
        return TRUE;
    } else if (newObjectHeightCandidateCount == 1) {
        *newObjectHeight = newObjectHeightCandidates[0].val;
        return TRUE;
    }

    if (newObjectHeightCandidateCount != 0) {
        *newObjectHeight = newObjectHeightCandidates[0].val;
        return TRUE;
    }

    return FALSE;
}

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

void BDHC_Load(NARC *narc, const int bdhcSize, BDHC *bdhc, u8 *buffer);

void BDHC_KillLoad(SysTask *sysTask);
