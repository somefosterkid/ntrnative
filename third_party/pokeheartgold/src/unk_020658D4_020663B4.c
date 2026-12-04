#include "global.h"
#include "unk_0206A0BC.h"
#include "port_ds_addr.h"

#include "overworld_anim_manager.h"
#include "sys_task.h"

typedef struct LocalMapObject LocalMapObject;
void sub_02066420(LocalMapObject *param0, OverworldAnimManager *param1);
OverworldAnimManager *ov01_021FFF5C(LocalMapObject *param0, int param1);
void MapObject_ClearSingleMovement(LocalMapObject *mapObj);
void MapObject_ClearEndMovement(LocalMapObject *mapObj);
void sub_02066420(LocalMapObject *mapObj, OverworldAnimManager *param1);
OverworldAnimManager *sub_0206642C(LocalMapObject *param0);
void MapObject_SetFlagsBits(LocalMapObject *mapObj, u32 flag);
BOOL sub_0205F73C(const LocalMapObject *mapObj);
OverworldAnimManager *sub_0206642C(LocalMapObject *mapObj);
void *sub_0205F394(LocalMapObject *mapObj);

int sub_020663B4(LocalMapObject *mapObj, UnkStruct_0206A0BC *param1);
int sub_020663E4(LocalMapObject *mapObj, UnkStruct_0206A0BC *param1);
void sub_02066420(LocalMapObject *mapObj, OverworldAnimManager *param1);

int sub_020663B4(LocalMapObject *mapObj, UnkStruct_0206A0BC *param1) {
    if (param1->unk_02 == 0) {
        OverworldAnimManager *v0 = ov01_021FFF5C(mapObj, param1->unk_01);

        sub_02066420(mapObj, v0);
    }

    MapObject_ClearSingleMovement(mapObj);
    MapObject_ClearEndMovement(mapObj);
    param1->unk_00++;

    return 0;
}

int sub_020663E4(LocalMapObject *mapObj, UnkStruct_0206A0BC *param1) {
    if (param1->unk_02 == 0) {
        OverworldAnimManager *v0 = sub_0206642C(mapObj);

        if (v0 == 0L) {
            if (sub_0205F73C(mapObj) == 1) {
                v0 = ov01_021FFF5C(mapObj, param1->unk_01);
                sub_02066420(mapObj, v0);
            }
        }

        MapObject_SetFlagsBits(mapObj, (1 << 20));
    }

    return 0;
}

void sub_02066420(LocalMapObject *mapObj, OverworldAnimManager *param1) {
    UnkStruct_0206A0BC *v0 = sub_0205F394(mapObj);
#if defined(SDK_PORT) || defined(NONMATCHING)
    v0->unk_04 = PortHg_DsAddr(param1);
#else
    v0->unk_04 = param1;
#endif
}
