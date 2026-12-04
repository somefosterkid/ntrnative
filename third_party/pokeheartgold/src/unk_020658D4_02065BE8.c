#include "global.h"
#include "unk_struct_02069_ca8.h"

typedef struct LocalMapObject LocalMapObject;


void MapObject_SetSingleMovement(LocalMapObject *mapObj);

void MapObject_ClearSingleMovement(LocalMapObject *mapObj);

void MapObject_ClearEndMovement(LocalMapObject *mapObj);

int sub_02065D24(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1);

void sub_02065D58(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1);

int sub_02065FBC(LocalMapObject *mapObj);

int sub_02065BE8(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1);

int sub_02065BE8(LocalMapObject *mapObj, UnkStruct_02069CA8 *param1) {
    MapObject_ClearSingleMovement(mapObj);
    MapObject_ClearEndMovement(mapObj);

    if (sub_02065D24(mapObj, param1) == 1) {
        sub_02065D58(mapObj, param1);

        if (sub_02065FBC(mapObj) == 1) {
            MapObject_SetSingleMovement(mapObj);
            param1->unk_00++;
            return 1;
        }
    }

    return 0;
}
