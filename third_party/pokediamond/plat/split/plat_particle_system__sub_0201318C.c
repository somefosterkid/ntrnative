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

void *ParticleSystem_LoadResourceFromNARC(enum NarcID narcID, int memberIndex, enum HeapID heapID)
{
    return NARC_AllocAndReadWholeMemberByIndexPair(narcID, memberIndex, heapID);
}

void ParticleSystem_SetResource(ParticleSystem *particleSystem, void *resource, enum VRAMAutoRelease autoRelease, BOOL uploadImmediately)
{
    GF_ASSERT(particleSystem->manager != NULL);
    GF_ASSERT(particleSystem->resource == NULL);

    particleSystem->vramAutoRelease = autoRelease;

    if (autoRelease & VRAM_AUTO_RELEASE_TEXTURE_FRM) {
        NNS_GfdGetFrmTexVramState(&particleSystem->textureVRAMState);
    } else if (autoRelease & VRAM_AUTO_RELEASE_TEXTURE_LNK) {
        for (int i = 0; i < MAX_TEXTURE_KEYS; i++) {
            particleSystem->textureKeys[i] = NNS_GFD_ALLOC_ERROR_TEXKEY;
        }
    }

    if (autoRelease & VRAM_AUTO_RELEASE_PALETTE_FRM) {
        NNS_GfdGetFrmPlttVramState(&particleSystem->paletteVRAMState);
    } else if (autoRelease & VRAM_AUTO_RELEASE_PALETTE_LNK) {
        for (int i = 0; i < MAX_PALETTE_KEYS; i++) {
            particleSystem->paletteKeys[i] = NNS_GFD_ALLOC_ERROR_PLTTKEY;
        }
    }

    particleSystem->resource = resource;

    if (uploadImmediately == TRUE) {
        ParticleSystem_UploadResourcesInternal(particleSystem);
    } else {
        SysTask_ExecuteAfterVBlank(ParticleSystem_VBlankResourceUploadInternal, particleSystem, 5);
    }
}

void ParticleSystem_UploadResourcesInternal(ParticleSystem *particleSystem)
{
    SPLManager_LoadResources(particleSystem->manager, particleSystem->resource);

    sUploadingParticleSystem = particleSystem;

    if (particleSystem->texAllocFunc == NULL) {
        SPLManager_UploadTextures(particleSystem->manager);
    } else {
        SPLManager_UploadTexturesEx(particleSystem->manager, particleSystem->texAllocFunc);
    }

    if (particleSystem->palAllocFunc == NULL) {
        SPLManager_UploadPalettes(particleSystem->manager);
    } else {
        SPLManager_UploadPalettesEx(particleSystem->manager, particleSystem->palAllocFunc);
    }

    sUploadingParticleSystem = NULL;
}

void ParticleSystem_VBlankResourceUploadInternal(SysTask *task, void *param)
{
    ParticleSystem *particleSystem = param;

    ParticleSystem_UploadResourcesInternal(particleSystem);
    SysTask_Done(task);
}

void ParticleSystem_RegisterTextureKey(NNSGfdTexKey key)
{
    GF_ASSERT(key != NNS_GFD_ALLOC_ERROR_TEXKEY);
    GF_ASSERT(sUploadingParticleSystem != NULL);

    ParticleSystem *particleSystem = sUploadingParticleSystem;

    for (int i = 0; i < MAX_TEXTURE_KEYS; i++) {
        if (particleSystem->textureKeys[i] == NNS_GFD_ALLOC_ERROR_TEXKEY) {
            particleSystem->textureKeys[i] = key;
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void ParticleSystem_RegisterPaletteKey(NNSGfdPlttKey key)
{
    GF_ASSERT(key != NNS_GFD_ALLOC_ERROR_PLTTKEY);
    GF_ASSERT(sUploadingParticleSystem != NULL);

    ParticleSystem *particleSystem = sUploadingParticleSystem;

    for (int i = 0; i < MAX_PALETTE_KEYS; i++) {
        if (particleSystem->paletteKeys[i] == NNS_GFD_ALLOC_ERROR_PLTTKEY) {
            particleSystem->paletteKeys[i] = key;
            return;
        }
    }

    GF_ASSERT(FALSE);
}

void ParticleSystem_Draw(ParticleSystem *particleSystem)
{
    if (particleSystem->camera != NULL) {
        Camera_ComputeProjectionMatrix(particleSystem->cameraProjection, particleSystem->camera);
        Camera_SetAsActive(particleSystem->camera);
        Camera_ComputeViewMatrix();
    }

    NNS_G3dGlbFlush();

    const MtxFx43 *viewMatrix = NNS_G3dGlbGetCameraMtx();
    SPLManager_Draw(particleSystem->manager, viewMatrix);

    if (particleSystem->camera != NULL) {
        Camera_ClearActive();
    }

    NNS_G3dGlbFlush();
}

void ParticleSystem_Update(ParticleSystem *particleSystem)
{
    SPLManager_Update(particleSystem->manager);
}

int ParticleSystem_GetActiveAmount(void)
{
    int count = 0;
    for (int i = 0; i < MAX_PARTICLE_SYSTEMS; i++) {
        if (sParticleSystems[i] != NULL) {
            count++;
        }
    }

    return count;
}

int ParticleSystem_DrawAll(void)
{
    int count = 0;
    for (int i = 0; i < MAX_PARTICLE_SYSTEMS; i++) {
        if (sParticleSystems[i] != NULL) {
            ParticleSystem_Draw(sParticleSystems[i]);
            count++;
        }
    }

    return count;
}

int ParticleSystem_UpdateAll(void)
{
    int count = 0;
    for (int i = 0; i < MAX_PARTICLE_SYSTEMS; i++) {
        if (sParticleSystems[i] != NULL) {
            ParticleSystem_Update(sParticleSystems[i]);
            count++;
        }
    }

    return count;
}

SPLEmitter *ParticleSystem_CreateEmitter(ParticleSystem *particleSystem, int resourceID, const VecFx32 *position);

SPLEmitter *ParticleSystem_CreateEmitterWithCallback(ParticleSystem *particleSystem, int resourceID, SPLEmitterCallback callback, void *param);

s32 ParticleSystem_GetActiveEmitterCount(ParticleSystem *particleSystem);

void ParticleSystem_DeleteAllEmitters(ParticleSystem *particleSystem);

void ParticleSystem_DeleteEmitter(ParticleSystem *particleSystem, SPLEmitter *emitter);

void *ParticleSystem_GetHeapStart(ParticleSystem *particleSystem);

void ParticleSystem_GetCameraUp(ParticleSystem *particleSystem, VecFx32 *up);

void ParticleSystem_SetCameraUp(ParticleSystem *particleSystem, const VecFx32 *up);

void *ParticleSystem_GetEmitterCallbackParam(void);

void ParticleSystem_GetDefaultCameraUp(VecFx32 *up);

Camera *ParticleSystem_GetCamera(ParticleSystem *particleSystem);

void ParticleSystem_SetCameraProjection(ParticleSystem *particleSystem, enum CameraProjection projection);

u8 ParticleSystem_GetCameraProjection(ParticleSystem *particleSystem);

void ParticleSystem_GetEmitterAxis(SPLEmitter *emitter, VecFx16 *axis);

void ParticleSystem_SetEmitterEmissionCount(SPLEmitter *emitter, fx32 count);

const void *ParticleSystem_GetEmitterBehaviorInternal(SPLEmitter *emitter, int behaviorType);

void ParticleSystem_SetEmitterGravityMagnitude(SPLEmitter *emitter, VecFx16 *magnitude);

void ParticleSystem_SetEmitterMagnetTarget(SPLEmitter *emitter, VecFx32 *target);

void ParticleSystem_GetEmitterMagnetTarget(SPLEmitter *emitter, VecFx32 *target);

void ParticleSystem_SetEmitterMagnetForce(SPLEmitter *emitter, fx16 *force);

void ParticleSystem_GetEmitterMagnetForce(SPLEmitter *emitter, fx16 *force);

void ParticleSystem_SetEmitterSpinAngle(SPLEmitter *emitter, u16 *angle);

void ParticleSystem_GetEmitterSpinAngle(SPLEmitter *emitter, u16 *angle);

void ParticleSystem_SetEmitterSpinAxis(SPLEmitter *emitter, u16 *axis);

void ParticleSystem_GetEmitterSpinAxis(SPLEmitter *emitter, u16 *axis);

void ParticleSystem_SetEmitterConvergenceTarget(SPLEmitter *emitter, VecFx32 *target);

void ParticleSystem_GetEmitterConvergenceTarget(SPLEmitter *emitter, VecFx32 *target);

void ParticleSystem_SetEmitterConvergenceForce(SPLEmitter *emitter, fx16 *force);

void ParticleSystem_GetEmitterConvergenceForce(SPLEmitter *emitter, fx16 *force);
