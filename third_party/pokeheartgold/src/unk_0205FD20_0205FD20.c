#include "global.h"

typedef struct LocalMapObject LocalMapObject;
void sub_0205F41C(LocalMapObject *mapObj);
void sub_02063A14(LocalMapObject *param0);

void sub_0205FD20(LocalMapObject *mapObj);

u32 MapObject_GetFlagsBitsMask(const LocalMapObject *mapObj, u32 flag);
void sub_0205F430(LocalMapObject *mapObj);
u32 sub_0205F5E8(const LocalMapObject *mapObj, u32 flag);
BOOL MapObject_CheckMovementPaused(const LocalMapObject *mapObj);
void sub_02062400(LocalMapObject *mapObj);
int sub_02063A1C(LocalMapObject *param0);
int sub_0205FD98(const LocalMapObject *mapObj);
void sub_0205FE0C(LocalMapObject *mapObj);
void sub_0205FE24(LocalMapObject *mapObj);
void sub_0205FE48(LocalMapObject *mapObj);
void sub_0205FE6C(LocalMapObject *mapObj);
void sub_0205FEA4(LocalMapObject *mapObj);
BOOL sub_0205FD98(const LocalMapObject *mapObj);
void sub_0205FD30(LocalMapObject *mapObj);

void sub_0205FD20(LocalMapObject *mapObj) {
    sub_0205F41C(mapObj);
    sub_02063A14(mapObj);
}

void sub_0205FD30(LocalMapObject *mapObj) {
    if (sub_0205F5E8(mapObj, 1 << 1)) {
        return;
    }

    sub_0205FE0C(mapObj);
    sub_0205FE24(mapObj);
    sub_0205FE48(mapObj);

    if (MapObject_GetFlagsBitsMask(mapObj, (1 << 4))) {
        sub_02062400(mapObj);
    } else if (MapObject_CheckMovementPaused(mapObj) == 0 && sub_0205FD98(mapObj) == 1 && sub_02063A1C(mapObj) == 0) {
        sub_0205F430(mapObj);
    }

    sub_0205FE6C(mapObj);
    sub_0205FEA4(mapObj);
}
