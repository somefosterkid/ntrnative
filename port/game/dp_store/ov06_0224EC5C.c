/* ov06_0224EC5C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define Sound_PlayEffect PlaySE

#include "../notwin/ov06_0224E8C4.h"
#include "constants/heap.h"
#include "easy3d_object.h"
#include "field/field_system.h"
#include "heap.h"
#include "overlay005/struct_ov5_021D1BEC_decl.h"
#include "sound_playback.h"

typedef struct HmEffectIndices {
    u8 animIndex[2];
    u8 modelIndex[2];
} HmEffectIndices;

extern const HmEffectIndices ov06_02252188;

void ov06_0224EC5C(UnkStruct_ov5_021D1BEC *param0, FieldSystem *fieldSystem, void *param2)
{
    UnkStruct_ov6_02248498 *v0 = param2;
    HmEffectIndices indices = ov06_02252188;
    int i;

    memset(v0, 0, sizeof(UnkStruct_ov6_02248498));
    HeapExp_FndInitAllocator(&v0->unk_1B8, HEAP_ID_FIELD1, 32);

    for (i = 0; i < 2; i++) {
        ov06_0224E948(&v0->unk_00[i], indices.modelIndex[i], indices.animIndex[i], 2, &v0->unk_1B8);
        ov06_0224E92C(fieldSystem->playerAvatar, &v0->unk_00[i].unk_00);
    }

    Easy3DObject_SetVisible(&v0->unk_00[1].unk_00, FALSE);
    Sound_PlayEffect(0x64D);
    v0->unk_1C8 = 0;
}
