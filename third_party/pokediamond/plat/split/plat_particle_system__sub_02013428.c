#include "particle_system.h"

#include <nitro.h>
#include <nitro/fx/fx_trig.h>
#include <string.h>

#include "camera.h"
#include "fx_util.h"
#include "heap.h"
#include "narc.h"
#include "spl_behavior.h"
#include "spl_manager.h"
#include "sys_task.h"
#include "sys_task_manager.h"

#define FIXED_POLYGON_ID 5
#define MIN_POLYGON_ID   6
#define MAX_POLYGON_ID   63

enum SPLBehaviorType {
    SPL_BEHAVIOR_GRAVITY = 0,
    SPL_BEHAVIOR_RANDOM,
    SPL_BEHAVIOR_MAGNET,
    SPL_BEHAVIOR_SPIN,
    SPL_BEHAVIOR_COLLISION_PLANE,
    SPL_BEHAVIOR_CONVERGENCE,
};

extern void *sParticleSystems[MAX_PARTICLE_SYSTEMS];

// Current callback parameter for the emitter creation callback.
extern void *sEmitterCallbackParam;

// Particle system whose resources are currently being uploaded to VRAM.
// Used so custom Texture/Palette allocators can save the resources.
// See ParticleSystem_Register*Key
extern ParticleSystem *sUploadingParticleSystem;

extern const VecFx32 sParticleSystemDefaultCameraPos;
extern const VecFx32 sParticleSystemDefaultCameraUp;
extern const VecFx32 sParticleSystemDefaultCameraTarget;

void *ParticleSystem00_AllocMemory(u32 size);
void *ParticleSystem01_AllocMemory(u32 size);
void *ParticleSystem02_AllocMemory(u32 size);
void *ParticleSystem03_AllocMemory(u32 size);
void *ParticleSystem04_AllocMemory(u32 size);
void *ParticleSystem05_AllocMemory(u32 size);
void *ParticleSystem06_AllocMemory(u32 size);
void *ParticleSystem07_AllocMemory(u32 size);
void *ParticleSystem08_AllocMemory(u32 size);
void *ParticleSystem09_AllocMemory(u32 size);
void *ParticleSystem10_AllocMemory(u32 size);
void *ParticleSystem11_AllocMemory(u32 size);
void *ParticleSystem12_AllocMemory(u32 size);
void *ParticleSystem13_AllocMemory(u32 size);
void *ParticleSystem14_AllocMemory(u32 size);
void *ParticleSystem15_AllocMemory(u32 size);
static inline void *ParticleSystem_AllocMemory(ParticleSystem *particleSystem, u32 size);
void ParticleSystem_UploadResourcesInternal(ParticleSystem *particleSystem);
void ParticleSystem_VBlankResourceUploadInternal(SysTask *task, void *param);

extern const SPLAllocFunc sParticleSystemAllocFuncs[16];

void ParticleSystem_ZeroAll(void);

ParticleSystem *ParticleSystem_New(SPLTexVRAMAllocFunc texAllocFunc, SPLPalVRAMAllocFunc palAllocFunc, void *heap, int heapSize, BOOL hasCamera, enum HeapID heapID);

void ParticleSystem_Free(ParticleSystem *particleSystem);

void ParticleSystem_FreeAll(void);

static inline void *ParticleSystem_AllocMemory(ParticleSystem *particleSystem, u32 size)
{
    void *allocated = particleSystem->heap;

    uintptr_t newHeapPos = (uintptr_t)particleSystem->heap + size;
    u32 offset = newHeapPos % 4;
    if (offset > 0) {
        newHeapPos += 4 - offset;
    }

    particleSystem->heap = (void *)newHeapPos;
    if (particleSystem->heap >= particleSystem->heapEnd) {
        GF_ASSERT(FALSE);
    }

    return allocated;
}

void *ParticleSystem00_AllocMemory(u32 size);

void *ParticleSystem01_AllocMemory(u32 size);

void *ParticleSystem02_AllocMemory(u32 size);

void *ParticleSystem03_AllocMemory(u32 size);

void *ParticleSystem04_AllocMemory(u32 size);

void *ParticleSystem05_AllocMemory(u32 size);

void *ParticleSystem06_AllocMemory(u32 size);

void *ParticleSystem07_AllocMemory(u32 size);

void *ParticleSystem08_AllocMemory(u32 size);

void *ParticleSystem09_AllocMemory(u32 size);

void *ParticleSystem10_AllocMemory(u32 size);

void *ParticleSystem11_AllocMemory(u32 size);

void *ParticleSystem12_AllocMemory(u32 size);

void *ParticleSystem13_AllocMemory(u32 size);

void *ParticleSystem14_AllocMemory(u32 size);

void *ParticleSystem15_AllocMemory(u32 size);

void *ParticleSystem_LoadResourceFromNARC(enum NarcID narcID, int memberIndex, enum HeapID heapID);

void ParticleSystem_SetResource(ParticleSystem *particleSystem, void *resource, enum VRAMAutoRelease autoRelease, BOOL uploadImmediately);

void ParticleSystem_UploadResourcesInternal(ParticleSystem *particleSystem);

void ParticleSystem_VBlankResourceUploadInternal(SysTask *task, void *param);

void ParticleSystem_RegisterTextureKey(NNSGfdTexKey key);

void ParticleSystem_RegisterPaletteKey(NNSGfdPlttKey key);

void ParticleSystem_Draw(ParticleSystem *particleSystem);

void ParticleSystem_Update(ParticleSystem *particleSystem);

int ParticleSystem_GetActiveAmount(void);

int ParticleSystem_DrawAll(void);

int ParticleSystem_UpdateAll(void);

SPLEmitter *ParticleSystem_CreateEmitter(ParticleSystem *particleSystem, int resourceID, const VecFx32 *position);

SPLEmitter *ParticleSystem_CreateEmitterWithCallback(ParticleSystem *particleSystem, int resourceID, SPLEmitterCallback callback, void *param);

s32 ParticleSystem_GetActiveEmitterCount(ParticleSystem *particleSystem);

void ParticleSystem_DeleteAllEmitters(ParticleSystem *particleSystem);

void ParticleSystem_DeleteEmitter(ParticleSystem *particleSystem, SPLEmitter *emitter);

void *ParticleSystem_GetHeapStart(ParticleSystem *particleSystem);

void ParticleSystem_GetCameraUp(ParticleSystem *particleSystem, VecFx32 *up);

void ParticleSystem_SetCameraUp(ParticleSystem *particleSystem, const VecFx32 *up);

void *ParticleSystem_GetEmitterCallbackParam(void);

void ParticleSystem_GetDefaultCameraUp(VecFx32 *up)
{
    *up = sParticleSystemDefaultCameraUp;
}

Camera *ParticleSystem_GetCamera(ParticleSystem *particleSystem)
{
    return particleSystem->camera;
}

void ParticleSystem_SetCameraProjection(ParticleSystem *particleSystem, enum CameraProjection projection)
{
    particleSystem->cameraProjection = projection;
}

u8 ParticleSystem_GetCameraProjection(ParticleSystem *particleSystem)
{
    return particleSystem->cameraProjection;
}

void ParticleSystem_GetEmitterAxis(SPLEmitter *emitter, VecFx16 *axis);

void ParticleSystem_SetEmitterEmissionCount(SPLEmitter *emitter, fx32 count)
{
    emitter->resource->header->emissionCount = count;
}

const void *ParticleSystem_GetEmitterBehaviorInternal(SPLEmitter *emitter, int behaviorType)
{
    int i; // Required to match

    int behaviorCount = emitter->resource->behaviorCount;
    if (behaviorCount == 0) {
        return NULL;
    }

    for (i = 0; i < behaviorCount; i++) {
        SPLBehavior *behavior = &emitter->resource->behaviors[i];

        if (behavior == NULL) {
            continue;
        }

        switch (behaviorType) {
        case SPL_BEHAVIOR_GRAVITY:
            if (behavior->applyFunc == SPLBehavior_ApplyGravity) {
                return behavior->object;
            }
            continue;
        case SPL_BEHAVIOR_RANDOM:
            if (behavior->applyFunc == SPLBehavior_ApplyRandom) {
                return behavior->object;
            }
            continue;
        case SPL_BEHAVIOR_MAGNET:
            if (behavior->applyFunc == SPLBehavior_ApplyMagnet) {
                return behavior->object;
            }
            continue;
        case SPL_BEHAVIOR_SPIN:
            if (behavior->applyFunc == SPLBehavior_ApplySpin) {
                return behavior->object;
            }
            continue;
        case SPL_BEHAVIOR_COLLISION_PLANE:
            if (behavior->applyFunc == SPLBehavior_ApplyCollisionPlane) {
                return behavior->object;
            }
            break;
        case SPL_BEHAVIOR_CONVERGENCE:
            if (behavior->applyFunc == SPLBehavior_ApplyConvergence) {
                return behavior->object;
            }
            continue;
        default:
            return NULL;
        }
    }

    return NULL;
}

void ParticleSystem_SetEmitterGravityMagnitude(SPLEmitter *emitter, VecFx16 *magnitude)
{
    SPLGravityBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_GRAVITY);
    if (behavior == NULL) {
        return;
    }

    behavior->magnitude = *magnitude;
}

void ParticleSystem_SetEmitterMagnetTarget(SPLEmitter *emitter, VecFx32 *target)
{
    SPLMagnetBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_MAGNET);
    if (behavior == NULL) {
        return;
    }

    behavior->target = *target;
}

void ParticleSystem_GetEmitterMagnetTarget(SPLEmitter *emitter, VecFx32 *target)
{
    SPLMagnetBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_MAGNET);
    if (behavior == NULL) {
        *target = (VecFx32) { 0, 0, 0 };
        return;
    }

    *target = behavior->target;
}

void ParticleSystem_SetEmitterMagnetForce(SPLEmitter *emitter, fx16 *force)
{
    SPLMagnetBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_MAGNET);
    if (behavior == NULL) {
        return;
    }

    behavior->force = *force;
}

void ParticleSystem_GetEmitterMagnetForce(SPLEmitter *emitter, fx16 *force)
{
    SPLMagnetBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_MAGNET);
    if (behavior == NULL) {
        *force = 0;
        return;
    }

    *force = behavior->force;
}

void ParticleSystem_SetEmitterSpinAngle(SPLEmitter *emitter, u16 *angle)
{
    SPLSpinBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_SPIN);
    if (behavior == NULL) {
        return;
    }

    behavior->angle = *angle;
}

void ParticleSystem_GetEmitterSpinAngle(SPLEmitter *emitter, u16 *angle)
{
    SPLSpinBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_SPIN);
    if (behavior == NULL) {
        *angle = 0;
        return;
    }

    *angle = behavior->angle;
}

void ParticleSystem_SetEmitterSpinAxis(SPLEmitter *emitter, u16 *axis)
{
    SPLSpinBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_SPIN);
    if (behavior == NULL) {
        return;
    }

    behavior->axis = *axis;
}

void ParticleSystem_GetEmitterSpinAxis(SPLEmitter *emitter, u16 *axis)
{
    SPLSpinBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_SPIN);
    if (behavior == NULL) {
        *axis = 0;
        return;
    }

    *axis = behavior->axis;
}

void ParticleSystem_SetEmitterConvergenceTarget(SPLEmitter *emitter, VecFx32 *target)
{
    SPLConvergenceBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_CONVERGENCE);
    if (behavior == NULL) {
        return;
    }

    behavior->target = *target;
}

void ParticleSystem_GetEmitterConvergenceTarget(SPLEmitter *emitter, VecFx32 *target)
{
    SPLConvergenceBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_CONVERGENCE);
    if (behavior == NULL) {
        *target = (VecFx32) { 0, 0, 0 };
        return;
    }

    *target = behavior->target;
}

void ParticleSystem_SetEmitterConvergenceForce(SPLEmitter *emitter, fx16 *force)
{
    SPLConvergenceBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_CONVERGENCE);
    if (behavior == NULL) {
        return;
    }

    behavior->force = *force;
}

void ParticleSystem_GetEmitterConvergenceForce(SPLEmitter *emitter, fx16 *force)
{
    SPLConvergenceBehavior *behavior = ParticleSystem_GetEmitterBehaviorInternal(emitter, SPL_BEHAVIOR_CONVERGENCE);
    if (behavior == NULL) {
        *force = 0;
        return;
    }

    *force = behavior->force;
}
