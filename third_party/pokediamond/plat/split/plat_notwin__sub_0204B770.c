/* BerryPatches_GetAdjacentObject: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "player_avatar.h"

#include "../notwin/sub_0204B70C.h"

int PlayerAvatar_GetXCoord(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetZCoord(PlayerAvatar *const playerAvatar);

s32 MapObjectManager_GetFirstObjectWithXAndZ(s32, s32, s32);

void BerryPatches_GetAdjacentObject(UnkStruct_sub_0204B770 *arg0, s32 arg1) {
    s32 temp_r2;
    s32 var_r4;

    var_r4 = PlayerAvatar_GetXCoord(arg0->unk_38);
    temp_r2 = PlayerAvatar_GetZCoord(arg0->unk_38);
    if (arg1 == 2) {
        var_r4 -= 1;
    } else if (arg1 == 3) {
        var_r4 += 1;
    }
    MapObjectManager_GetFirstObjectWithXAndZ(arg0->unk_34, var_r4, temp_r2 - 1);
}
