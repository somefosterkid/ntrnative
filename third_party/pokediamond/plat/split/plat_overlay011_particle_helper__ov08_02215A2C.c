#include "overlay011/particle_helper.h"

#include "camera.h"
#include "heap.h"
#include "particle_system.h"
#include "unk_0202419C.h"

u32 ParticleHelper_AllocTexVram(u32 param0, BOOL param1);
u32 ParticleHelper_AllocPalVram(u32 param0, BOOL param1);

ParticleSystem *ParticleHelper_CreateParticleSystem(enum HeapID heapID);

ParticleSystem *ov11_0221F888(enum HeapID heapID);

void ParticleHelper_FreeParticleSystem(ParticleSystem *ps)
{
    void *heap = ParticleSystem_GetHeapStart(ps);

    ParticleSystem_Free(ps);
    Heap_Free(heap);
}

void ParticleHelper_DrawParticleSystems(void)
{
    G3_ResetG3X();

    if (ParticleSystem_GetActiveAmount() == 0) {
        return;
    }

    int drawn = ParticleSystem_DrawAll();
    if (drawn > 0) {
        G3_ResetG3X();
        NNS_G2dSetupSoftwareSpriteCamera();
    }

    ParticleSystem_UpdateAll();
}

u32 ParticleHelper_AllocTexVram(u32 size, BOOL is4x4comp)
{
    NNSGfdTexKey texKey = NNS_GfdAllocTexVram(size, is4x4comp, 0);
    ParticleSystem_RegisterTextureKey(texKey);
    return NNS_GfdGetTexKeyAddr(texKey);
}

u32 ParticleHelper_AllocPalVram(u32 size, BOOL is4pal)
{
    NNSGfdPlttKey palKey = NNS_GfdAllocPlttVram(size, is4pal, 0);
    ParticleSystem_RegisterPaletteKey(palKey);
    return NNS_GfdGetPlttKeyAddr(palKey);
}
