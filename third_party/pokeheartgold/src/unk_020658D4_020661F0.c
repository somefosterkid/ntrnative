#include "global.h"
#include "unk_02069F48.h"
#include "port_ds_addr.h"

#include "field_types_def.h"
#include "map_object.h"

int sub_020661F0(LocalMapObject *mapObj, UnkStruct_02069F48 *param1);

int sub_020661F0(LocalMapObject *mapObj, UnkStruct_02069F48 *param1) {
#if defined(SDK_PORT) || defined(NONMATCHING)
    LocalMapObject *v0 = PortHg_HostAddr(param1->unk_08);
#else
    LocalMapObject *v0 = param1->unk_08;
#endif
    int v1 = MapObject_GetXCoord(mapObj);
    int v2 = MapObject_GetZCoord(mapObj);
    int v3 = MapObject_GetPreviousXCoord(v0);
    int v4 = MapObject_GetPreviousZCoord(v0);

    if (((v1 != v3) || (v2 != v4)) && ((MapObject_CheckSingleMovement(v0) == 1) || (!MapObject_GetFlagsBitsMask(v0, (MapObjectFlagBits)(MAPOBJECTFLAG_UNK11 | MAPOBJECTFLAG_UNK12 | MAPOBJECTFLAG_MOVEMENT_PAUSED))))) {
        return 1;
    }

    return 0;
}
