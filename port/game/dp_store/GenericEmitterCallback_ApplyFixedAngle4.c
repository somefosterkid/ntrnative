/* GenericEmitterCallback_ApplyFixedAngle4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle_anim/battle_anim_system.h"
#include "battle_anim/generic_emitter_callback.h"
#include "camera.h"
#include "particle_system.h"
#include "spl_emitter.h"

void Camera_SetAnglePos(const CameraAngle *angle, Camera *camera);
extern const CameraAngle ov08_0222C278[6];

BOOL GenericEmitterCallback_ApplyFixedAngle4(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    CameraAngle angleContest;
    CameraAngle angleBattle;

    angleContest.x = ov08_0222C278[2].x;
    angleContest.y = ov08_0222C278[2].y;
    angleContest.z = ov08_0222C278[2].z;
    angleBattle.x = ov08_0222C278[5].x;
    angleBattle.y = ov08_0222C278[5].y;
    angleBattle.z = ov08_0222C278[5].z;

    Camera *camera = ParticleSystem_GetCamera(data->particleSys);
    ParticleSystem_SetCameraProjection(data->particleSys, CAMERA_PROJECTION_ORTHOGRAPHIC);

    if (BattleAnimSystem_IsContest(data->battleAnimSys) == TRUE) {
        Camera_SetAnglePos(&angleContest, camera);
    } else {
        Camera_SetAnglePos(&angleBattle, camera);
    }

    return TRUE;
}
