/* GenericEmitterCallback_ApplyFixedAngle1: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_anim/generic_emitter_callback.h"
#include "camera.h"
#include "particle_system.h"
#include "spl_emitter.h"

extern const CameraAngle ov08_0222C278[6];
void Camera_SetAnglePos(const CameraAngle *angle, Camera *camera);

BOOL GenericEmitterCallback_ApplyFixedAngle1(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    CameraAngle angle = ov08_0222C278[4];
    Camera *camera = ParticleSystem_GetCamera(data->particleSys);

    ParticleSystem_SetCameraProjection(data->particleSys, CAMERA_PROJECTION_ORTHOGRAPHIC);

    Camera_SetAnglePos(&angle, camera);

    return TRUE;
}
