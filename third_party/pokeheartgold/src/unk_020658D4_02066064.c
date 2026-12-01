#include "global.h"
#include "unk_02069F48.h"

#include "field_types_def.h"
#include "map_object.h"

int sub_020661F0(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

int sub_0206623C(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

int sub_02066064(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

int sub_02066064(LocalMapObject *mapObj, UnkStruct_02069F48 *param1) {
    MapObject_ClearSingleMovement(mapObj);
    MapObject_ClearEndMovement(mapObj);

    if (sub_020661F0(mapObj, param1) == 1) {
        if (sub_0206623C(mapObj, param1) == 1) {
            MapObject_SetSingleMovement(mapObj);
            param1->unk_00++;
            return 1;
        }
    }

    return 0;
}
