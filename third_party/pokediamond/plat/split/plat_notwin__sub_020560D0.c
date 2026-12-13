/* PlayerAvatar_SetIceMovement: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

s32 sub_02056B5C(PlayerAvatar *, MapObject *, enum MovementAction);
int PlayerAvatar_GetUnk20(PlayerAvatar *playerAvatar);
enum MovementAction sub_0205AFDC(int targetDir, enum MovementAction movementAction);

void PlayerAvatar_SetIceMovement(PlayerAvatar *arg0, s32 arg1) {
    MapObject *temp_r7;
    enum MovementAction var_r4;
    s32 temp_r0;

    temp_r7 = PlayerAvatar_GetMapObject(arg0);
    var_r4 = MOVEMENT_ACTION_WALK_FAST_NORTH;
    temp_r0 = PlayerAvatar_GetUnk20(arg0);
    switch (temp_r0) {                              /* irregular */
    case 1:
        var_r4 = MOVEMENT_ACTION_WALK_SLIGHTLY_FASTER_NORTH;
        break;
    case 2:
        var_r4 = MOVEMENT_ACTION_WALK_FASTER_NORTH;
        break;
    case 3:
        var_r4 = MOVEMENT_ACTION_WALK_FASTER_NORTH;
        break;
    }
    sub_02056B5C(arg0, temp_r7, sub_0205AFDC(arg1, var_r4));
}
