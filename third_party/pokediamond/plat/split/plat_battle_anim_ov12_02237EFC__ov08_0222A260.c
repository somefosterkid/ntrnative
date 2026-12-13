#include "battle_anim/ov12_02237EFC.h"

#include <nitro.h>
#include <string.h>

#include "battle_anim/battle_anim_system.h"
#include "battle_anim/battle_particle_util.h"
#include "battle_anim/struct_ov12_02237EFC.h"
#include "battle_anim/struct_ov12_02237F38.h"

#include "heap.h"
#include "particle_system.h"
#include "spl.h"
#include "sys_task.h"
#include "sys_task_manager.h"

typedef struct UnkStruct_ov12_02238004_t {
    int unk_00;
    enum HeapID heapID;
    ParticleEffectTemplate particleEffectTemplate;
    ParticleSystem *unk_10;
    SPLEmitter *unk_14;
    SysTask *unk_18;
    int unk_1C;
    BOOL unk_20;
} UnkStruct_ov12_02238004;

typedef struct UnkStruct_ov12_02237F98_t {
    enum HeapID heapID;
    UnkStruct_ov12_02237EFC unk_04;
    UnkStruct_ov12_02238004 *unk_08[16];
} UnkStruct_ov12_02237F98;

static void ov12_02238030(SysTask *param0, void *param1);
static void ov12_02238054(UnkStruct_ov12_02238004 *param0, SPLEmitterCallback param1);
static void ov12_02238080(SPLEmitter *param0);
int ov12_02238088(int param0);

UnkStruct_ov12_02237F98 *ov12_02237EFC(enum HeapID heapID, UnkStruct_ov12_02237EFC *param1);

UnkStruct_ov12_02238004 *ov12_02237F38(UnkStruct_ov12_02237F98 *param0, ParticleEffectTemplate *particleEffectTemplate);

void ov12_02237F74(UnkStruct_ov12_02237F98 *param0);

void ov12_02237F98(UnkStruct_ov12_02237F98 *param0);

UnkStruct_ov12_02238004 *ov12_02237FC8(enum HeapID heapID, ParticleEffectTemplate *particleEffectTemplate);

void ov12_02238004(UnkStruct_ov12_02238004 *param0);

BOOL ov12_0223802C(UnkStruct_ov12_02238004 *param0);

void ov12_02238030(SysTask *param0, void *param1);

void ov12_02238054(UnkStruct_ov12_02238004 *param0, SPLEmitterCallback param1);

void ov12_02238080(SPLEmitter *param0);

int ov12_02238088(int param0)
{
    const int v0[] = {
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0
    };
    int v1 = param0 - 5;

    if (v1 >= NELEMS(v0)) {
        GF_ASSERT(FALSE);
        return 0;
    }

    return v0[v1];
}
