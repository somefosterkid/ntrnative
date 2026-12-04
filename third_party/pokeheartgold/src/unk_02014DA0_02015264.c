#include "global.h"
#include "filesystem.h"

#include "particle_system.h"

#include "sys_task.h"
#include "constants/heap.h"
#include "library/spl_emitter.h"
#include "library/spl_manager.h"
#include "camera.h"
#include "filesystem_files_def.h"
#include "sys_task_api.h"

void *sub_02015264(NarcId narcId, int fileId, enum HeapID heapID);

enum VRAMAutoRelease {
    VRAM_AUTO_RELEASE_NONE = 0,

    VRAM_AUTO_RELEASE_TEXTURE_FRM = (1 << 0),
    VRAM_AUTO_RELEASE_TEXTURE_LNK = (1 << 1),
    VRAM_AUTO_RELEASE_PALETTE_FRM = (1 << 2),
    VRAM_AUTO_RELEASE_PALETTE_LNK = (1 << 3),
};
void sub_02015300(ParticleSystem *particleSystem);
void sub_02015340(SysTask *task, void *param);
void sub_0201526C(ParticleSystem *particleSystem, void *resource, enum VRAMAutoRelease autoRelease, BOOL uploadImmediately);

void *sub_02015264(NarcId narcId, int fileId, enum HeapID heapID) {
    return AllocAndReadWholeNarcMemberByIdPair(narcId, fileId, heapID);
}

void sub_0201526C(ParticleSystem *particleSystem, void *resource, enum VRAMAutoRelease autoRelease, BOOL uploadImmediately) {
    ((particleSystem->manager != 0L) ? (void)0 : GF_AssertFail());
    ((particleSystem->resource == 0L) ? (void)0 : GF_AssertFail());

    particleSystem->vramAutoRelease = autoRelease;

    if (autoRelease & VRAM_AUTO_RELEASE_TEXTURE_FRM) {
        NNS_GfdGetFrmTexVramState(&particleSystem->textureVRAMState);
    } else if (autoRelease & VRAM_AUTO_RELEASE_TEXTURE_LNK) {
        for (int i = 0; i < 16; i++) {
            particleSystem->texKeys[i] = (u32)0x0;
        }
    }

    if (autoRelease & VRAM_AUTO_RELEASE_PALETTE_FRM) {
        NNS_GfdGetFrmPlttVramState(&particleSystem->paletteVRAMState);
    } else if (autoRelease & VRAM_AUTO_RELEASE_PALETTE_LNK) {
        for (int i = 0; i < 16; i++) {
            particleSystem->plttKeys[i] = (u32)0x0;
        }
    }

    particleSystem->resource = resource;

    if (uploadImmediately == 1) {
        sub_02015300(particleSystem);
    } else {
        SysTask_CreateOnVWaitQueue(sub_02015340, particleSystem, 5);
    }
}
