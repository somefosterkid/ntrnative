#ifndef LAYER_CAMERA_H
#define LAYER_CAMERA_H

#include <nitro/types.h>
#include "camera_perspective_projection.h"
#include "camera_position_history.h"

typedef struct Camera {
    CameraPerspectiveProjection perspective;
    CameraLookAt lookAt;
    fx32 distance;
    CameraAngle angle;
    union { u8 projection; u8 perspectiveType; };
    union { u16 fovY; u16 perspectiveAngle; };
    union { VecFx32 prevTargetPos; VecFx32 lastTarget; };
    union { const VecFx32 *targetPos; const VecFx32 *curTarget; };
    union { BOOL trackTargetX; BOOL enableOffsetX; };
    union { BOOL trackTargetY; BOOL enableOffsetY; };
    union { BOOL trackTargetZ; BOOL enableOffsetZ; };
    CameraPositionHistory *history;
} Camera;

#endif // LAYER_CAMERA_H
