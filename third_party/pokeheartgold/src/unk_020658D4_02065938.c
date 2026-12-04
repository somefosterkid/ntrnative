#include "global.h"
#include "unk_02069F48.h"

typedef struct LocalMapObject LocalMapObject;


void *sub_0205F394(LocalMapObject *mapObj);

int sub_02065CD0(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

extern int (*const _020FE414[])(LocalMapObject *, UnkStruct_02069F48 *);

int sub_02066064(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

int sub_020660A0(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

void sub_02065938(LocalMapObject *mapObj);

void sub_02065938(LocalMapObject *mapObj) {
    UnkStruct_02069F48 *v0 = sub_0205F394(mapObj);

    if (sub_02065CD0(mapObj, v0) == 0) {
        return;
    }

    while (_020FE414[v0->unk_00](mapObj, v0) == 1) {
        (void)0;
    }
}

extern int (*const _020FE424[])(LocalMapObject *, UnkStruct_02069F48 *);

void sub_02065968(LocalMapObject *mapObj);

void sub_02065968(LocalMapObject *mapObj) {
    UnkStruct_02069F48 *v0 = sub_0205F394(mapObj);

    if (sub_02065CD0(mapObj, v0) == 0) {
        return;
    }

    while (_020FE424[v0->unk_00](mapObj, v0) == 1) {
        (void)0;
    }
}
