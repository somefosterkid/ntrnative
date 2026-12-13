/* ov05_021E6218: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/player_avatar.h"
#include "player_avatar.h"
#include "player_move.h"

s32 ov05_021E62B4(s32, PlayerAvatar *, s32, enum AvatarMoveState);
s32 ov05_021E65EC(s32, PlayerAvatar *, s32, enum AvatarMoveState);
s32 ov05_021E6714(s32, PlayerAvatar *, s32, enum AvatarMoveState);
s32 FieldSystem_TryGetStuckInDeepMud(s32, PlayerAvatar *, s32, enum AvatarMoveState);

s32 ov05_021E6218(s32 arg0, PlayerAvatar *arg1, s32 arg2, s32 arg3) {
    enum AvatarMoveState sp0;

    sp0 = PlayerAvatar_GetMoveStateFromPlayerAvatarState(arg1, arg2);
    if ((1 & arg3) && (ov05_021E62B4(arg0, arg1, arg2, sp0) == 1)) {
        return 1;
    }
    if ((2 & arg3) && (ov05_021E6714(arg0, arg1, arg2, sp0) == 1)) {
        return 1;
    }
    if (ov05_021E65EC(arg0, arg1, arg2, sp0) == 1) {
        return 1;
    }
    if (FieldSystem_TryGetStuckInDeepMud(arg0, arg1, arg2, sp0) == 1) {
        return 1;
    }
    return 0;
}
