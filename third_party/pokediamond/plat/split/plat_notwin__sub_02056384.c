/* sub_02056384: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"
#include "struct_decls/map_object.h"

s32 sub_02056B5C(s32, MapObject *, enum MovementAction);
void MapObject_SetNextFacingDirection(MapObject *mapObj, int dir);
enum MovementAction sub_0205AFDC(int targetDir, enum MovementAction movementAction);

void sub_02056384(s32 arg0, MapObject *arg1, s32 arg2) {
    sub_02056B5C(arg0, arg1, sub_0205AFDC(arg2, MOVEMENT_ACTION_WALK_ON_SPOT_FASTER_NORTH));
    MapObject_SetNextFacingDirection(arg1, arg2);
}
