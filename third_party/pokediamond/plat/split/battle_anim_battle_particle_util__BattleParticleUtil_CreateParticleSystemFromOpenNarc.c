#include "battle_anim/battle_particle_util.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/emitter_callbacks.h"
#include "battle_anim/generic_emitter_callback.h"
#include "overlay011/particle_helper.h"

#include "narc.h"
#include "particle_system.h"
#include "spl.h"

void BattleAnimEmitterCb_Nop(SPLEmitter *emitter);

extern const SPLEmitterCallback sEmitterCallbackTable[23];

void BattleAnimEmitterCb_Nop(SPLEmitter *emitter);

ParticleSystem *BattleParticleUtil_CreateParticleSystem(enum HeapID heapID, int narcMemberIndex, BOOL uploadResImmediately);

ParticleSystem *BattleParticleUtil_CreateParticleSystemEx(enum HeapID heapID, enum NarcID narcID, int memberIndex, BOOL uploadResImmediately);

void *BattleParticleUtil_ReadMemberFromNARC(NARC *narc, int memberIdx, enum HeapID heapID);

ParticleSystem *BattleParticleUtil_CreateParticleSystemFromOpenNarc(NARC *narc, enum HeapID heapID, int memberIdx, BOOL uploadImmediately)
{
    ParticleSystem *particleSys = ov11_0221F888(heapID);

    void *resource = BattleParticleUtil_ReadMemberFromNARC(narc, memberIdx, heapID);
    ParticleSystem_SetResource(particleSys, resource, VRAM_AUTO_RELEASE_TEXTURE_LNK | VRAM_AUTO_RELEASE_PALETTE_LNK, uploadImmediately);

    return particleSys;
}

SPLEmitter *BattleParticleUtil_CreateEmitter(ParticleSystem *ps, int resourceID, int callbackID, void *battleAnimSystemPtr);

void BattleParticleUtil_FreeParticleSystem(ParticleSystem *ps);
