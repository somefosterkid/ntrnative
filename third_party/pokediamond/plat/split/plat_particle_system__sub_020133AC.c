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

#if defined(SDK_PORT) || defined(NONMATCHING)
void *sParticleSystems[MAX_PARTICLE_SYSTEMS] __asm__("dp_plat_particle_system_sParticleSystems") __attribute__((weak));
#else
static void *sParticleSystems[MAX_PARTICLE_SYSTEMS];
#endif

// Current callback parameter for the emitter creation callback.
/* dp81: D/P keeps this TU's statics in one .bss block at UNK_021C4850 (the unk_ gaps are other statics of D/P's TU) */
extern struct DPStatics_UNK_021C4850 {
    unsigned char unk_00[4];
    void *sEmitterCallbackParam;
} UNK_021C4850;


// Particle system whose resources are currently being uploaded to VRAM.
// Used so custom Texture/Palette allocators can save the resources.
// See ParticleSystem_Register*Key
#if defined(SDK_PORT) || defined(NONMATCHING)
ParticleSystem *sUploadingParticleSystem __asm__("dp_plat_particle_system_sUploadingParticleSystem") __attribute__((weak));
#else
static ParticleSystem *sUploadingParticleSystem;
#endif

#if defined(SDK_PORT) || defined(NONMATCHING)
const VecFx32 sParticleSystemDefaultCameraPos __asm__("dp_plat_particle_system_sParticleSystemDefaultCameraPos") __attribute__((weak)) = VEC_FX32(0, 0, 4);
#else
static const VecFx32 sParticleSystemDefaultCameraPos = VEC_FX32(0, 0, 4);
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
const VecFx32 sParticleSystemDefaultCameraUp __asm__("dp_plat_particle_system_sParticleSystemDefaultCameraUp") __attribute__((weak)) = VEC_FX32(0, 1, 0);
#else
static const VecFx32 sParticleSystemDefaultCameraUp = VEC_FX32(0, 1, 0);
#endif
#if defined(SDK_PORT) || defined(NONMATCHING)
const VecFx32 sParticleSystemDefaultCameraTarget __asm__("dp_plat_particle_system_sParticleSystemDefaultCameraTarget") __attribute__((weak)) = VEC_FX32(0, 0, 0);
#else
static const VecFx32 sParticleSystemDefaultCameraTarget = VEC_FX32(0, 0, 0);
#endif

static void *ParticleSystem00_AllocMemory(u32 size);
static void *ParticleSystem01_AllocMemory(u32 size);
static void *ParticleSystem02_AllocMemory(u32 size);
static void *ParticleSystem03_AllocMemory(u32 size);
static void *ParticleSystem04_AllocMemory(u32 size);
static void *ParticleSystem05_AllocMemory(u32 size);
static void *ParticleSystem06_AllocMemory(u32 size);
static void *ParticleSystem07_AllocMemory(u32 size);
static void *ParticleSystem08_AllocMemory(u32 size);
static void *ParticleSystem09_AllocMemory(u32 size);
static void *ParticleSystem10_AllocMemory(u32 size);
static void *ParticleSystem11_AllocMemory(u32 size);
static void *ParticleSystem12_AllocMemory(u32 size);
static void *ParticleSystem13_AllocMemory(u32 size);
static void *ParticleSystem14_AllocMemory(u32 size);
static void *ParticleSystem15_AllocMemory(u32 size);
static inline void *ParticleSystem_AllocMemory(ParticleSystem *particleSystem, u32 size);
static void ParticleSystem_UploadResourcesInternal(ParticleSystem *particleSystem);
static void ParticleSystem_VBlankResourceUploadInternal(SysTask *task, void *param);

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

SPLEmitter *ParticleSystem_CreateEmitterWithCallback(ParticleSystem *particleSystem, int resourceID, SPLEmitterCallback callback, void *param)
{
    UNK_021C4850.sEmitterCallbackParam = param;
    SPLEmitter *emitter = SPLManager_CreateEmitterWithCallback(particleSystem->manager, resourceID, callback);
    UNK_021C4850.sEmitterCallbackParam = NULL;
    particleSystem->lastAddedEmitter = emitter;

    return emitter;
}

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
