#ifndef LAYER_MAP_MATRIX_H
#define LAYER_MAP_MATRIX_H

#include <nitro/types.h>

typedef struct MapMatrix {
    u8 width;
    u8 height;
    union { u8 matrixID; u8 matrix_id; };
    struct MapMatrixData data;
} MapMatrix;

#endif // LAYER_MAP_MATRIX_H
