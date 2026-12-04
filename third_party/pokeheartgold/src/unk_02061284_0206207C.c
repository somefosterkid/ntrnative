#include "global.h"
#include "map_object.h"

typedef struct {
    s8 unk_00;
    s8 unk_01;
    u8 unk_02;
    u8 unk_03;
} UnkStruct_02065550;

extern const int _020FD7E0[2][4];

void sub_0206207C(LocalMapObject *mapObj, UnkStruct_02065550 *param1);

void sub_0206207C(LocalMapObject *mapObj, UnkStruct_02065550 *param1) {
    int v0, v1 = MapObject_GetFacingDirection(mapObj);

    for (v0 = 0; (v0 < 4 && v1 != _020FD7E0[param1->unk_01][v0]); v0++) {
        (void)0;
    }

    ((v0 < 4) ? (void)0 : GF_AssertFail());

    param1->unk_00 = v1;

    v0 = (v0 + 1) % 4;
    v1 = _020FD7E0[param1->unk_01][v0];

    if (MapObject_GetFlagsBitsMask(mapObj, MAPOBJECTFLAG_UNK7)) {
        param1->unk_02 = 1;
    } else {
        param1->unk_02 = 0;
    }

    MapObject_SetFacingDirection(mapObj, v1);
    MapObject_SetFlagsBits(mapObj, MAPOBJECTFLAG_UNK7);
}

void sub_020620F8(LocalMapObject *mapObj, UnkStruct_02065550 *param1);

void sub_020620F8(LocalMapObject *mapObj, UnkStruct_02065550 *param1) {
    if (param1->unk_02 == 0) {
        MapObject_ClearFlagsBits(mapObj, MAPOBJECTFLAG_UNK7);
    }
}
