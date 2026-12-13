/* sub_02056288: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/movement_actions.h"

s32 MapObject_GetFacingDirection(s32);
s32 sub_02056B5C(s32, s32, enum MovementAction);
enum MovementAction sub_0205AFDC(int targetDir, enum MovementAction movementAction);

void sub_02056288(s32 arg0, s32 arg1) {
    sub_02056B5C(arg0, arg1, sub_0205AFDC(MapObject_GetFacingDirection(arg1), MOVEMENT_ACTION_FACE_NORTH));
}
