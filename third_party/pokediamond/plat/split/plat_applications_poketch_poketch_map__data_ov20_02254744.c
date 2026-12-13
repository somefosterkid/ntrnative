#include "applications/poketch/poketch_map.h"

#include <nitro.h>

#include "constants/fieldmap.h"

const u16 mapPositionsX[] = {
    26,
    32,
    38,
    44,
    50,
    56,
    62,
    68,
    74,
    80,
    86,
    92,
    98,
    104,
    110,
    116,
    122,
    128,
    134,
    140,
    146,
    152,
    158,
    164,
    170,
    176,
    182,
    188,
    194,
    200
};

extern const u16 mapPositionsY[33];

void PoketchMap_GetPositionOnMap(u32 x, u32 y, u32 *mapX, u32 *mapY);

void PoketchMap_GetHiddenLocationPosition(int hiddenLocation, u32 *mapX, u32 *mapY);

BOOL PoketchMap_GetPositionFromMapID(enum MapFileID mapID, u32 *x, u32 *y);
