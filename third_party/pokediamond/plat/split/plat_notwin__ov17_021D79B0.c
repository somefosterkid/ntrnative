/* ov17_021D79B0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "sprite_resource.h"

#include "../notwin/ov17_021D78D0.h"

void ov17_021D79B0(UnkStruct_ov17_021D79B0 *arg0, s32 arg1) {
    SpriteResourceCollection_Remove(arg0->unk_40, SpriteResourceCollection_Find(arg0->unk_40, arg1));
}
