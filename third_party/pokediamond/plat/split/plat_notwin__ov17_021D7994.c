/* ov17_021D7994: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "sprite_resource.h"

#include "../notwin/ov17_021D78D0.h"

void ov17_021D7994(UnkStruct_ov17_021D7994 *arg0, enum NarcID arg1, s32 arg2, s32 arg3, s32 arg4) {
    SpriteResourceCollection_Add(arg0->unk_4C, arg1, arg2, arg3, arg4, SPRITE_RESOURCE_ANIM, HEAP_ID_14);
}
