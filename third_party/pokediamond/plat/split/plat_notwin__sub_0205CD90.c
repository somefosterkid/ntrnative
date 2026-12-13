/* ApproachingTrainerTask_SwitchMovementTypeNone: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "struct_decls/map_object.h"
#include "unk_020655F4.h"

#include "../notwin/sub_0205CD90.h"

s32 ApproachingTrainerTask_SwitchMovementTypeNone(UnkStruct_sub_0205CD90 *arg0) {
    sub_020656AC(arg0->unk_24);
    MapObject_SwitchMovementType(arg0->unk_24, 0U);
    arg0->unk_00 = 0x11;
    return 1;
}
