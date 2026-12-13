#include "battle_anim/generic_emitter_callback_camera.h"

#include <nitro.h>
#include <string.h>

#include "constants/battle/battle_anim.h"

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_anim_util.h"
#include "battle_anim/generic_emitter_callback.h"

#include "camera.h"
#include "particle_system.h"
#include "spl.h"

static void GenericEmitterCallback_GetCameraParams(GenericEmitterCallbackData *data, int params[EMITTER_CAMERA_PARAM_COUNT]);
static BOOL GenericEmitterCallback_ApplyFixedAngle0(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static BOOL GenericEmitterCallback_ApplyFixedAngle1(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static BOOL GenericEmitterCallback_ApplyExplicitAngle(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyFixedAngle3(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyFixedAngle4(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyFixedAngle5(SPLEmitter *emitter, GenericEmitterCallbackData *data);
BOOL GenericEmitterCallback_ApplyFixedAngle6(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static BOOL GenericEmitterCallback_ApplyStartBattlerTarget(SPLEmitter *emitter, GenericEmitterCallbackData *data);
static BOOL GenericEmitterCallback_ApplyEndBattlerTarget(SPLEmitter *emitter, GenericEmitterCallbackData *data);

extern BOOL (*const sCameraFuncs[9])(SPLEmitter *, GenericEmitterCallbackData *);

void GenericEmitterCallback_GetCameraParams(GenericEmitterCallbackData *data, int params[EMITTER_CAMERA_PARAM_COUNT]);

BOOL GenericEmitterCallback_ApplyFixedAngle0(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyFixedAngle1(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyExplicitAngle(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyFixedAngle3(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyFixedAngle4(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyFixedAngle5(SPLEmitter *emitter, GenericEmitterCallbackData *data)
{
    CameraAngle angle = { DEG_TO_IDX_U16(272.817), DEG_TO_IDX_U16(32.696), DEG_TO_IDX_U16(22.5) + 1 };
    Camera *camera = ParticleSystem_GetCamera(data->particleSys);

    ParticleSystem_SetCameraProjection(data->particleSys, CAMERA_PROJECTION_ORTHOGRAPHIC);
    Camera_SetAngleAroundTarget(&angle, camera);

    return TRUE;
}

BOOL GenericEmitterCallback_ApplyFixedAngle6(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyStartBattlerTarget(SPLEmitter *emitter, GenericEmitterCallbackData *data);

BOOL GenericEmitterCallback_ApplyEndBattlerTarget(SPLEmitter *emitter, GenericEmitterCallbackData *data);

void GenericEmitterCallback_ApplyCameraFunc(int funcID, SPLEmitter *emitter, GenericEmitterCallbackData *data);
