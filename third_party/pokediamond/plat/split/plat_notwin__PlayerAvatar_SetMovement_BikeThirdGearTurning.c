/* PlayerAvatar_SetMovement_BikeThirdGearTurning: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

s32 sub_02056B5C(PlayerAvatar *, MapObject *, enum MovementAction);
s32 sub_020572EC(PlayerAvatar *, MapObject *, s32);
void MapObject_SetNextFacingDirection(MapObject *mapObj, int dir);
void PlayerAvatar_ClearUnk20ClearFlag2(PlayerAvatar *playerAvatar);
enum MovementAction sub_0205AFDC(int targetDir, enum MovementAction movementAction);

void PlayerAvatar_SetMovement_BikeThirdGearTurning(PlayerAvatar *arg0, MapObject *arg1, s32 arg2) {
    PlayerAvatar_ClearUnk20ClearFlag2(arg0);
    if (sub_020572EC(arg0, arg1, arg2) != 1) {
        sub_02056B5C(arg0, arg1, sub_0205AFDC(arg2, MOVEMENT_ACTION_WALK_ON_SPOT_FASTER_NORTH));
        MapObject_SetNextFacingDirection(arg1, arg2);
        PlayerAvatar_ClearUnk20ClearFlag2(arg0);
    }
}
