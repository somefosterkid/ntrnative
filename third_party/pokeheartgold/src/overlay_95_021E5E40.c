#include "global.h"
#include "library/spl_emitter.h"

#include "constants/heap.h"

#include "heap.h"
#include "library/spl_particle.h"

struct ParticleSystem;
struct SPLEmitter;
struct SPLParticle;
typedef struct ParticleSystem ParticleSystem;
void sub_02014EBC(ParticleSystem *particleSystem);
void *sub_020154D0(ParticleSystem *particleSystem);
void ov95_021E5E40(ParticleSystem *ps);
void ov95_021E5E58(SPLEmitter *emitter);

void ov95_021E5E40(ParticleSystem *ps) {
    void *heap = sub_020154D0(ps);

    sub_02014EBC(ps);
    Heap_Free(heap);
}

void ov95_021E5E58(SPLEmitter *emitter) {
    VecFx32 v0 = { 0, 0, 0 };
    SPL_SetEmitterPosition(emitter, &v0);
}
