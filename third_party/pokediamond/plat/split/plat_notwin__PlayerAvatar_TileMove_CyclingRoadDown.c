/* PlayerAvatar_TileMove_CyclingRoadDown: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"
#include "player_avatar.h"
#include "struct_decls/map_object.h"

s32 sub_02056B5C(PlayerAvatar *, MapObject *, enum MovementAction);
void PlayerAvatar_ClearUnk20ClearFlag2(PlayerAvatar *playerAvatar);
void PlayerAvatar_SetFlag2(PlayerAvatar *playerAvatar, int param1);
void PlayerAvatar_SetUnk10(PlayerAvatar *playerAvatar, int param1);
void PlayerAvatar_SetUnk20(MapObject *mapObj, u32 script);
u32 sub_02056B74(PlayerAvatar *playerAvatar, MapObject *mapObj, int direction);
enum MovementAction sub_0205AFDC(int targetDir, enum MovementAction movementAction);

s32 PlayerAvatar_TileMove_CyclingRoadDown(PlayerAvatar *arg0) {
    MapObject *temp_r0;

    temp_r0 = PlayerAvatar_GetMapObject(arg0);
    if (sub_02056B74(arg0, temp_r0, 1) == 0) {
        sub_02056B5C(arg0, temp_r0, sub_0205AFDC(1, MOVEMENT_ACTION_WALK_FASTER_NORTH));
        PlayerAvatar_SetUnk10(arg0, 1);
        PlayerAvatar_SetUnk20((MapObject *) arg0, 3U);
        return 1;
    }
    sub_02056B5C(arg0, temp_r0, sub_0205AFDC(1, MOVEMENT_ACTION_FACE_SOUTH));
    PlayerAvatar_ClearUnk20ClearFlag2(arg0);
    PlayerAvatar_SetUnk10(arg0, 0);
    PlayerAvatar_SetFlag2(arg0, 0);
    return 1;
}
