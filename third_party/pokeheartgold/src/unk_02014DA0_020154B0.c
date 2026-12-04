#include "global.h"

#include "particle_system.h"

#include "library/spl_emitter.h"
#include "library/spl_manager.h"

typedef struct Camera Camera;

BOOL sub_020154B0(ParticleSystem *particleSystem);
void Camera_SetLookAtCamUp(const VecFx32 *up, Camera *camera);
void sub_020154B8(ParticleSystem *particleSystem);
void sub_020154C4(ParticleSystem *particleSystem, SPLEmitter *emitter);
void *sub_020154D0(ParticleSystem *particleSystem);
void sub_020154D4(ParticleSystem *particleSystem, VecFx32 *up);
void sub_020154E4(ParticleSystem *particleSystem, const VecFx32 *up);

BOOL sub_020154B0(ParticleSystem *particleSystem) {
    return particleSystem->manager->act_emtr_list.node_num;
}

void sub_020154B8(ParticleSystem *particleSystem) {
    SPLManager_DeleteAllEmitters(particleSystem->manager);
}

void sub_020154C4(ParticleSystem *particleSystem, SPLEmitter *emitter) {
    SPLManager_DeleteEmitter(particleSystem->manager, emitter);
}

void *sub_020154D0(ParticleSystem *particleSystem) {
    return particleSystem->heapStart;
}

void sub_020154D4(ParticleSystem *particleSystem, VecFx32 *up) {
    *up = particleSystem->cameraUp;
}

void sub_020154E4(ParticleSystem *particleSystem, const VecFx32 *up) {
    particleSystem->cameraUp = *up;
    Camera_SetLookAtCamUp(up, particleSystem->camera);
}
