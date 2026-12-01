#include "global.h"
#include "port_ds_addr.h"

#include "field_types_def.h"
#include "map_object.h"
#include "unk_02069F48.h"

void sub_020661CC(void *param_1, UnkStruct_02069F48 *param_2, LocalMapObject *param_3);

void sub_020661CC(void *param_1, UnkStruct_02069F48 *param_2, LocalMapObject *param_3) {
    u32 uVar1;

    param_2->unk_01 = 1;
    uVar1 = MapObject_GetXCoord(param_3);
    param_2->unk_02 = (s16)uVar1;
    uVar1 = MapObject_GetZCoord(param_3);
    param_2->unk_04 = (s16)uVar1;
    param_2->unk_06 = 0xff;
#if defined(SDK_PORT) || defined(NONMATCHING)
    param_2->unk_08 = PortHg_DsAddr(param_3); // a DS address: the buffer is saved with the map object
#else
    param_2->unk_08 = param_3;
#endif
    return;
}
