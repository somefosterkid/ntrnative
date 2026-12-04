#include "global.h"
#include "unk_02062108_0206249C.h"

typedef struct LocalMapObject LocalMapObject;


u32 MapObjectMovementCmd016_Step0(LocalMapObject *param_1);

u32 MapObjectMovementCmd016_Step0(LocalMapObject *param_1) {
    sub_020624CC(param_1, 0, 0x4000, 4, 4);
    return 1;
}

u32 MapObjectMovementCmd017_Step0(LocalMapObject *param_1);

u32 MapObjectMovementCmd017_Step0(LocalMapObject *param_1) {
    sub_020624CC(param_1, 1, 0x4000, 4, 4);
    return 1;
}

u32 MapObjectMovementCmd018_Step0(LocalMapObject *param_1);

u32 MapObjectMovementCmd018_Step0(LocalMapObject *param_1) {
    sub_020624CC(param_1, 2, 0x4000, 4, 4);
    return 1;
}

u32 MapObjectMovementCmd019_Step0(LocalMapObject *param_1);

u32 MapObjectMovementCmd019_Step0(LocalMapObject *param_1) {
    sub_020624CC(param_1, 3, 0x4000, 4, 4);
    return 1;
}
