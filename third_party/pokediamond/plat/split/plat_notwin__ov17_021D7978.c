/* ov17_021D7978: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "sprite_resource.h"

#include "../notwin/ov17_021D78D0.h"

void ov17_021D7978(UnkStruct_ov17_021D7978 *arg0, enum NarcID arg1, s32 arg2, s32 arg3, s32 arg4) {
    SpriteResourceCollection_Add(arg0->unk_48, arg1, arg2, arg3, arg4, SPRITE_RESOURCE_CELL, HEAP_ID_14);
}
