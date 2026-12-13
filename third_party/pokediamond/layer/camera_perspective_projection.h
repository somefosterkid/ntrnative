#ifndef LAYER_CAMERA_PERSPECTIVE_PROJECTION_H
#define LAYER_CAMERA_PERSPECTIVE_PROJECTION_H

#include <nitro/types.h>

typedef struct CameraPerspectiveProjection {
    union { fx32 sinFovY; fx32 fovySin; };
    union { fx32 cosFovY; fx32 fovyCos; };
    union { fx32 aspectRatio; fx32 aspect; };
    union { fx32 nearClip; fx32 near; };
    union { fx32 farClip; fx32 far; };
} CameraPerspectiveProjection;
typedef CameraPerspectiveProjection CameraPerspective;   // D/P name

#endif // LAYER_CAMERA_PERSPECTIVE_PROJECTION_H
