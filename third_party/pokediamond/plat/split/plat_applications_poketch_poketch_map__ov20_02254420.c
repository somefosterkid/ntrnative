#include "applications/poketch/poketch_map.h"

#include <nitro.h>

#include "constants/fieldmap.h"

extern const u16 mapPositionsX[30];

extern const u16 mapPositionsY[33];

void PoketchMap_GetPositionOnMap(u32 x, u32 y, u32 *mapX, u32 *mapY)
{
    GF_ASSERT(x < NELEMS(mapPositionsX));
    GF_ASSERT(y < NELEMS(mapPositionsY));

    if (x >= NELEMS(mapPositionsX)) {
        x = 0;
    }

    if (y >= NELEMS(mapPositionsY)) {
        y = 0;
    }

    *mapX = mapPositionsX[x];
    *mapY = mapPositionsY[y];
}

void PoketchMap_GetHiddenLocationPosition(int hiddenLocation, u32 *mapX, u32 *mapY);

BOOL PoketchMap_GetPositionFromMapID(enum MapFileID mapID, u32 *x, u32 *y);
