#ifndef LAYER_CAMERA_ANGLE_H
#define LAYER_CAMERA_ANGLE_H

#include <nitro/types.h>

typedef struct CameraAngle {
    u16 x;
    u16 y;
    u16 z;
    union { u16 padding_06; u16 unused; };
} CameraAngle;

#endif // LAYER_CAMERA_ANGLE_H
