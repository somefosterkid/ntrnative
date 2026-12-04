#include "global.h"

typedef struct LocalMapObject LocalMapObject;

s32 sub_02062958(LocalMapObject *, s32, s32, s16, u16, s16, u16);

s32 MapObjectMovementCmd051_Step0(LocalMapObject *arg0);

s32 MapObjectMovementCmd051_Step0(LocalMapObject *arg0) {
    sub_02062958(arg0, 3, 0, 8, 3, 0, 0x200);
    return 1;
}
