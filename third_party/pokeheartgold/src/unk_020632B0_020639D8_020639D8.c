#include "global.h"

typedef struct LocalMapObject LocalMapObject;

void sub_020632B0(LocalMapObject *, u32, u32, s16, s8, s16, u16);

u32 MapObjectMovementCmd111_Step18(LocalMapObject *param_1);

u32 MapObjectMovementCmd111_Step18(LocalMapObject *param_1) {
    sub_020632B0(param_1, 3, 0, 1, 1, 9, 3);
    return 1;
}
