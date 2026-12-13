/* BerryPatches_GetTargetPatch: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "player_avatar.h"

#include "../notwin/sub_0204B70C.h"

int PlayerAvatar_GetXCoord(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetZCoord(PlayerAvatar *const playerAvatar);

s32 MapObjectManager_GetFirstObjectWithXAndZ(s32, s32, s32);

void BerryPatches_GetTargetPatch(UnkStruct_sub_0204B7A0 *arg0, UnkStruct_sub_0204B7A0_1 *arg1) {
    s32 temp_r0;
    s32 temp_r7;
    s32 var_r4;

    temp_r7 = PlayerAvatar_GetXCoord(arg0->unk_38);
    var_r4 = PlayerAvatar_GetZCoord(arg0->unk_38);
    temp_r0 = arg1->unk_04;
    if (temp_r0 == 0) {
        var_r4 -= 1;
    } else if (temp_r0 == 1) {
        var_r4 += 1;
    } else {
        ErrorHandling_AssertFail();
    }
    MapObjectManager_GetFirstObjectWithXAndZ(arg0->unk_34, temp_r7, var_r4);
}
