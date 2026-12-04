#ifndef POKEHEARTGOLD_OVERLAY_07_BALL_PARTICLE_EFFECT_H
#define POKEHEARTGOLD_OVERLAY_07_BALL_PARTICLE_EFFECT_H

#include "constants/heap.h"

#include "particle_system.h"

// The poke ball particle effect work: ov07_02232D20 allocates it, ov07_02232D80 starts the emitters, ov07_02232DF4 polls
// them and ov07_02232E10 frees it. sizeof == 0x24 on the DS; the pointer is 8 bytes on the host, so every access is by field.
typedef struct BallParticleEffectParams {
    s16 x;             // the ball sprite's screen position (ov07_02232CD8 places the emitters there)
    s16 y;
    int ballId;        // picks the particle file (ov07_0223261C) and its resource count (ov07_02232630)
    enum HeapID heapID;
    int resourceIndex; // the resource to start, 0xFF = the whole file
    int useDefaultFile; // nonzero: the fixed file 0x403 and every resource
} BallParticleEffectParams;

typedef struct BallParticleEffect {
    BallParticleEffectParams params;
    u32 unk14;                      // never accessed
    ParticleSystem *particleSystem; // DS 0x18
    int resourceCount;              // DS 0x1C
    int fileId;                     // DS 0x20 the particle file's member index
} BallParticleEffect;

BallParticleEffect *ov07_02232D20(BallParticleEffectParams *params);
void ov07_02232D80(BallParticleEffect *effect);
BOOL ov07_02232DF4(BallParticleEffect *effect);
void ov07_02232E10(BallParticleEffect *effect);

#endif // POKEHEARTGOLD_OVERLAY_07_BALL_PARTICLE_EFFECT_H
