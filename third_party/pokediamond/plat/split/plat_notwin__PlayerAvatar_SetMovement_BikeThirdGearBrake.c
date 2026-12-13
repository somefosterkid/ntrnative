/* PlayerAvatar_SetMovement_BikeThirdGearBrake: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "map_object.h"
#include "player_avatar.h"
#include "player_move.h"
#include "sound_playback.h"
#include "struct_decls/map_object.h"

s32 PlayerAvatar_ClearUnk20ClearFlag2(PlayerAvatar *);
s32 PlayerAvatar_DecelerateBike(void);
s32 PlayerAvatar_GetMovementActionFromSpeed(PlayerAvatar *, s32);
s32 PlayerAvatar_GetNextFacingDirection(PlayerAvatar *);
s32 PlayerAvatar_SetFlag2(PlayerAvatar *, s32);
s32 sub_02056B5C(PlayerAvatar *, MapObject *, s32);
s32 sub_0205AFDC(s32, s32);

void PlayerAvatar_SetMovement_BikeThirdGearBrake(PlayerAvatar *arg0, MapObject *arg1) {
    s32 sp4;
    s32 sp0;
    s32 temp_r0;
    u32 temp_r0_2;

    sp0 = PlayerAvatar_DecelerateBike();
    temp_r0 = PlayerAvatar_GetNextFacingDirection(arg0);
    temp_r0_2 = PlayerAvatar_CheckCollision(arg0, arg1, temp_r0);
    if (4 & temp_r0_2) {
        sp4 = sub_0205AFDC(temp_r0, 0x38);
    } else if (0x40 & temp_r0_2) {
        sp4 = sub_0205AFDC(temp_r0, 0);
        PlayerAvatar_ClearUnk20ClearFlag2(arg0);
    } else if (temp_r0_2 != 0) {
        sp0 = 0;
        sp4 = sub_0205AFDC(temp_r0, 0x1C);
        if (!(8 & temp_r0_2)) {
            Sound_PlayEffect(0x601U);
        }
        MapObject_Turn(arg1, temp_r0);
        PlayerAvatar_ClearUnk20ClearFlag2(arg0);
    } else {
        sp4 = PlayerAvatar_GetMovementActionFromSpeed(arg0, temp_r0);
    }
    if (sp0 == 0) {
        PlayerAvatar_SetFlag2(arg0, 0);
    }
    sub_02056B5C(arg0, arg1, sp4);
}
