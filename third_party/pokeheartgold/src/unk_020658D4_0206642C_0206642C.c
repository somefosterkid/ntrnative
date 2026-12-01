#include "global.h"
#include "port_ds_addr.h"
#include "overworld_anim_manager.h"

#include "field_types_def.h"
#include "map_object.h"

OverworldAnimManager *sub_0206642C(LocalMapObject *param_1);

OverworldAnimManager *sub_0206642C(LocalMapObject *param_1) {
    u8 *puVar1;

    puVar1 = sub_0205F394(param_1);
#if defined(SDK_PORT) || defined(NONMATCHING)
    return PortHg_HostAddr(*(u32 *)(puVar1 + 4)); // saved as a DS address
#else
    return *(OverworldAnimManager **)(puVar1 + 4);
#endif
}

void sub_02066438(LocalMapObject *param_1);

void sub_02066438(LocalMapObject *param_1) {
    u8 *puVar1;

    puVar1 = sub_0205F394(param_1);
    puVar1[2] = 1;
    return;
}
