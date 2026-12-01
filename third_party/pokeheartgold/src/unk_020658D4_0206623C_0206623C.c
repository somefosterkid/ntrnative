#include "global.h"
#include "port_ds_addr.h"
#include "unk_02069F48.h"

#include "field_types_def.h"

s32 GetDeltaXByFacingDirection(u32 direction);

u16 sub_02061200(s32 x1, s32 z1, s32 x2, s32 z2);

s32 GetDeltaYByFacingDirection(s32 direction);

u16 sub_0206234C(int dir, int acmd);

void MapObject_ForceSetHeldMovement(LocalMapObject *, u32);

u32 MapObject_GetXCoord(LocalMapObject *actor);

s16 MapObject_GetZCoord(LocalMapObject *actor);

s16 MapObject_GetPreviousXCoord(LocalMapObject *actor);

s16 MapObject_GetPreviousZCoord(LocalMapObject *actor);

u32 sub_0206623C(LocalMapObject *param_1, UnkStruct_02069F48 *work);

u32 sub_0206623C(LocalMapObject *param_1, UnkStruct_02069F48 *work) {
    int x;
    s32 z;
    int ox;
    s16 oz;
    s16 ix;
    s16 iz;
    u16 dir;
    u16 acmd;

    x = MapObject_GetXCoord(param_1);
    z = MapObject_GetZCoord(param_1);
#if defined(SDK_PORT) || defined(NONMATCHING)
    ox = MapObject_GetXCoord(PortHg_HostAddr(work->unk_08));
    oz = MapObject_GetZCoord(PortHg_HostAddr(work->unk_08));
    ix = MapObject_GetPreviousXCoord(PortHg_HostAddr(work->unk_08));
    iz = MapObject_GetPreviousZCoord(PortHg_HostAddr(work->unk_08));
#else
    ox = MapObject_GetXCoord(work->unk_08);
    oz = MapObject_GetZCoord(work->unk_08);
    ix = MapObject_GetPreviousXCoord(work->unk_08);
    iz = MapObject_GetPreviousZCoord(work->unk_08);
#endif
    if (x == ox && z == oz) {
        return 0;
    }
    dir = sub_02061200(x, z, ix, iz);
    x += GetDeltaXByFacingDirection((u16)dir);
    z += GetDeltaYByFacingDirection((u16)dir);
    if (x != ox || z != oz) {
        acmd = sub_0206234C(dir, 0xc);
        MapObject_ForceSetHeldMovement(param_1, acmd);
        return 1;
    }
    return 0;
}
