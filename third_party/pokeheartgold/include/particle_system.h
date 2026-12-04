#ifndef POKEHEARTGOLD_PARTICLE_SYSTEM_H
#define POKEHEARTGOLD_PARTICLE_SYSTEM_H

// ParticleSystem: merged by tools/hg/promote.py from 14 m2c local copies (2 variants, base
// src/unk_02014DA0_02014EBC.c) and 1 accesses; fields at every accessed offset, pads elsewhere.

#include <nitro/fx/fx.h>
#include <nnsys/gfd.h>

typedef u32 (*SPLTexVRAMAllocFunc)(u32 size, BOOL is4x4comp);
typedef u32 (*SPLPalVRAMAllocFunc)(u32 size, BOOL is4pal);

struct Camera;
struct SPLEmitter;
struct SPLManager;

typedef struct ParticleSystem {
    struct SPLManager *manager;
    void *resource;
    struct SPLEmitter *lastAddedEmitter;
    void *heapStart;
    void *heap;
    void *heapEnd;
    SPLTexVRAMAllocFunc texAllocFunc;
    SPLPalVRAMAllocFunc palAllocFunc;
    struct Camera *camera;
    VecFx32 sLotoId;
    u16 cameraFov;
    VecFx32 cameraPos;
    VecFx32 cameraUp;
    VecFx32 cameraTarget;
    union {
        NNSGfdFrmTexVramState textureVRAMState;
        u32 texKeys[16]; // 0x58: VRAM texture keys allocated while this system uploads (sub_02015354)
    };
    union {
        NNSGfdFrmPlttVramState paletteVRAMState;
        u32 plttKeys[16]; // 0x98: VRAM palette keys (sub_02015394)
    };
    u8 vramAutoRelease;
    u8 unused2;
    u8 id;
    u8 cameraProjection;
} ParticleSystem;

// sizeof(ParticleSystem) == 0xdc

#endif // POKEHEARTGOLD_PARTICLE_SYSTEM_H
