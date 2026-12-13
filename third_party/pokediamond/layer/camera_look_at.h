#ifndef LAYER_CAMERA_LOOK_AT_H
#define LAYER_CAMERA_LOOK_AT_H

#include <nitro/types.h>

typedef struct CameraLookAt {
    union { VecFx32 position; VecFx32 camPos; };
    union { VecFx32 target; VecFx32 camTarget; };
    union { VecFx32 up; VecFx32 camUp; };
} CameraLookAt;

#endif // LAYER_CAMERA_LOOK_AT_H
