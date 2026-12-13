/* aliasfix (rn1): D/P `Camera_SetAnglePos` is NOT Platinum `Camera_SetAngleAroundSelf` (pair audit: contradicted). Platinum's prototype of Camera_SetAngleAroundSelf under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_CAMERA_SETANGLEPOS_H
#define DPCALL_CAMERA_SETANGLEPOS_H

#include "camera.h"

void Camera_SetAnglePos(const CameraAngle *angle, Camera *camera);

#endif
