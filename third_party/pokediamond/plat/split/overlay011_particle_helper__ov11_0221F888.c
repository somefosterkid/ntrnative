#include "overlay011/particle_helper.h"

#include "camera.h"
#include "heap.h"
#include "particle_system.h"
#include "unk_0202419C.h"

u32 ParticleHelper_AllocTexVram(u32 param0, BOOL param1);
u32 ParticleHelper_AllocPalVram(u32 param0, BOOL param1);

ParticleSystem *ParticleHelper_CreateParticleSystem(enum HeapID heapID);

ParticleSystem *ov11_0221F888(enum HeapID heapID)
{
    void *heap = Heap_Alloc(heapID, 0x4200);

    ParticleSystem *ps = ParticleSystem_New(ParticleHelper_AllocTexVram, ParticleHelper_AllocPalVram, heap, 0x4200, TRUE, heapID);
    Camera *camera = ParticleSystem_GetCamera(ps);

    if (camera != NULL) {
        Camera_SetClipping(FX32_ONE, FX32_CONST(900), camera);
    }

    return ps;
}

void ParticleHelper_FreeParticleSystem(ParticleSystem *ps);

void ParticleHelper_DrawParticleSystems(void);

u32 ParticleHelper_AllocTexVram(u32 size, BOOL is4x4comp);

u32 ParticleHelper_AllocPalVram(u32 size, BOOL is4pal);
