#ifndef LAYER_LOCATION_H
#define LAYER_LOCATION_H

#include <nitro/types.h>

typedef struct Location {
    union { u32 mapHeaderID; u32 mapId; };
    int warpId;
    int x;
    union { int z; u32 y; };
    union { int faceDirection; u32 direction; };
} Location;

#endif // LAYER_LOCATION_H
