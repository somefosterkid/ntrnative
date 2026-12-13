/* sub_02056938: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

s32 MapObject_GetNextFacingDirection(MapObject *);
s32 PlayerAvatar_AccelerateBike(PlayerAvatar *);
enum MovementAction PlayerAvatar_GetMovementActionFromSpeed(PlayerAvatar *, s32);
s32 PlayerAvatar_SetUnk24Unk28(PlayerAvatar *, s32, s32);
s32 sub_02056B5C(PlayerAvatar *, MapObject *, enum MovementAction);
s32 sub_020572D4(PlayerAvatar *);
s32 sub_020572EC(PlayerAvatar *, MapObject *, s32);
void MapObject_SetNextFacingDirection(MapObject *mapObj, int dir);
BOOL PlaySE(u16 seqID);
void PlayerAvatar_ClearUnk20ClearFlag2(PlayerAvatar *playerAvatar);
int PlayerAvatar_GetUnk20(PlayerAvatar *playerAvatar);
void PlayerAvatar_SetFlag0(PlayerAvatar *playerAvatar, int param1);
void PlayerAvatar_SetFlag6(MapObject *mapObj);
u32 sub_02056B74(PlayerAvatar *playerAvatar, MapObject *mapObj, int direction);
enum MovementAction sub_0205AFDC(int targetDir, enum MovementAction movementAction);

void sub_02056938(PlayerAvatar *arg0, MapObject *arg1, s32 arg2) {
    enum MovementAction sp0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    u32 temp_r0;

    temp_r0 = sub_02056B74(arg0, arg1, arg2);
    if (4 & temp_r0) {
        sp0 = sub_0205AFDC(arg2, MOVEMENT_ACTION_JUMP_FAR_NORTH);
        PlayerAvatar_AccelerateBike(arg0);
        sub_020572D4(arg0);
        PlayerAvatar_SetFlag6((MapObject *) arg0);
    } else if (0x10 & temp_r0) {
        if (PlayerAvatar_GetUnk20(arg0) >= 3) {
            sp0 = PlayerAvatar_GetMovementActionFromSpeed(arg0, arg2);
            PlayerAvatar_SetFlag6((MapObject *) arg0);
            PlayerAvatar_SetFlag0(arg0, 1);
        } else {
            sp0 = sub_0205AFDC(arg2, MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_NORTH);
            if (!(8 & temp_r0)) {
                PlaySE(0x601U);
            }
            MapObject_SetNextFacingDirection(arg1, arg2);
            PlayerAvatar_ClearUnk20ClearFlag2(arg0);
        }
    } else if (0x40 & temp_r0) {
        temp_r0_2 = MapObject_GetNextFacingDirection(arg1);
        sp0 = sub_0205AFDC(temp_r0_2, MOVEMENT_ACTION_FACE_NORTH);
        MapObject_SetNextFacingDirection(arg1, temp_r0_2);
        PlayerAvatar_ClearUnk20ClearFlag2(arg0);
        PlayerAvatar_SetUnk24Unk28(arg0, -1, -1);
    } else if (temp_r0 != 0) {
        if (sub_020572EC(arg0, arg1, arg2) == 0) {
            sp0 = sub_0205AFDC(arg2, MOVEMENT_ACTION_WALK_ON_SPOT_SLOW_NORTH);
            if (!(8 & temp_r0)) {
                PlaySE(0x601U);
            }
            MapObject_SetNextFacingDirection(arg1, arg2);
            PlayerAvatar_ClearUnk20ClearFlag2(arg0);
        } else {
            temp_r0_3 = MapObject_GetNextFacingDirection(arg1);
            sp0 = sub_0205AFDC(temp_r0_3, MOVEMENT_ACTION_FACE_NORTH);
            MapObject_SetNextFacingDirection(arg1, temp_r0_3);
            PlayerAvatar_ClearUnk20ClearFlag2(arg0);
            PlayerAvatar_SetUnk24Unk28(arg0, -1, -1);
        }
    } else {
        sp0 = PlayerAvatar_GetMovementActionFromSpeed(arg0, arg2);
        PlayerAvatar_AccelerateBike(arg0);
        sub_020572D4(arg0);
        PlayerAvatar_SetFlag6((MapObject *) arg0);
    }
    sub_02056B5C(arg0, arg1, sp0);
}
