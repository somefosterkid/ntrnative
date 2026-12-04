#include "global.h"
#include "unk_struct_02069_ca8.h"

typedef struct LocalMapObject LocalMapObject;


void *sub_0205F394(LocalMapObject *mapObj);

void MapObject_ClearFlag18(LocalMapObject *mapObj, int param1);

int sub_02065CD0(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1);

extern int (*const _020FE404[])(LocalMapObject *, UnkStruct_02069CA8 *);

int sub_02065BE8(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1);

int sub_02065C2C(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1);

void sub_02065900(LocalMapObject *mapObj);

void sub_02065900(LocalMapObject *mapObj) {
    UnkStruct_02069CA8 *v0 = sub_0205F394(mapObj);

    if (sub_02065CD0(mapObj, v0) == 0) {
        return;
    }

    MapObject_ClearFlag18(mapObj, 0);

    while (_020FE404[v0->unk_00](mapObj, v0) == 1) {
        (void)0;
    }
}
