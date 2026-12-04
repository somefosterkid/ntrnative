#include "global.h"
#include "library/spl_particle.h"
#include "library/spl_resource.h"
#include "library/spl_emitter.h"
#include "library/spl_texture.h"
#include "library/spl_manager.h"
#include "constants/heap.h"
#include "egg_hatch_particle_system.h"
#include "filesystem_files_def.h"

struct ParticleSystem;
struct SPLEmitter;
struct SPLParticle;
typedef struct ParticleSystem ParticleSystem;
void sub_02014EBC(ParticleSystem *particleSystem);
void *sub_020154D0(ParticleSystem *particleSystem);
void Heap_Free(void *ptr);
enum CameraProjection {
    CAMERA_PROJECTION_PERSPECTIVE = 0,
    CAMERA_PROJECTION_ORTHOGRAPHIC,
    CAMERA_PROJECTION_COUNT
};
void sub_02015528(ParticleSystem *particleSystem, enum CameraProjection projection);
void *Heap_Alloc(u32 heapID, u32 size);
ParticleSystem *sub_02077584(enum HeapID heapID, int narcID, int narcMemberIdx);

void sub_020775AC(ParticleSystem *ps);
void sub_020775C4(SPLEmitter *param0);
EggHatchParticleSystem *sub_02077604(EggHatchParticleSystemArgs *args);

void sub_020775AC(ParticleSystem *ps) {
    void *heap = sub_020154D0(ps);

    sub_02014EBC(ps);
    Heap_Free(heap);
}

void sub_020775C4(SPLEmitter *param0) {
    VecFx32 v0 = { 0, 0, 0 };

    VEC_Set(&v0, 0, 8 * 172, 0);
    SPL_SetEmitterPosition(param0, &v0);
}

EggHatchParticleSystem *sub_02077604(EggHatchParticleSystemArgs *args) {
    EggHatchParticleSystem *eps = Heap_Alloc(args->heapID, sizeof(EggHatchParticleSystem));

    ((eps != 0L) ? (void)0 : GF_AssertFail());

    eps->args = *args;
    eps->ps = sub_02077584(eps->args.heapID, NARC_a_1_1_9, eps->args.narcIdx);

    sub_02015528(eps->ps, CAMERA_PROJECTION_ORTHOGRAPHIC);

    return eps;
}
