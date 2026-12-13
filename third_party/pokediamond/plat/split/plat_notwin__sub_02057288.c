/* PlayerAvatar_MoveCoordsInDirection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object_move.h"
#include "player_avatar.h"

s32 sub_02059BF4(s32);
s32 sub_02059C00(s32);
int PlayerAvatar_GetXCoord(PlayerAvatar *const playerAvatar);
int PlayerAvatar_GetZCoord(PlayerAvatar *const playerAvatar);

void PlayerAvatar_MoveCoordsInDirection(PlayerAvatar *arg0, int arg1, int *arg2, int *arg3) {
    PlayerAvatar *sp0;
    s32 temp_r4;
    s32 temp_r6;

    sp0 = arg0;
    temp_r6 = PlayerAvatar_GetXCoord(arg0);
    *arg2 = temp_r6 + sub_02059BF4(arg1);
    temp_r4 = PlayerAvatar_GetZCoord(arg0);
    *arg3 = temp_r4 + sub_02059C00(arg1);
}
