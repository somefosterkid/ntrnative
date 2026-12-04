#include "global.h"

#include "map_object.h"
#include "overlay_01_021F944C.h"

#include "billboard.h"
#include "billboard_gfx_sequence.h"








void ov01_021F7DD0(LocalMapObject *mapObj);

extern void (*const Unk_ov5_021FF3D4[])(LocalMapObject *, Billboard *, MapObjectBillboardWorkA *, int);
extern void (*const Unk_ov5_021FF420[])(LocalMapObject *, Billboard *, MapObjectBillboardWorkA *, int);
void ov01_021F7DFC(LocalMapObject *mapObj);

void ov01_021F7DD0(LocalMapObject *mapObj) {
    MapObjectBillboardWorkE *v0;
    VecFx32 v1 = { 0, 0, 0 };

    v0 = (MapObjectBillboardWorkE *)sub_0205F40C(mapObj);

    ov01_021F95A8(mapObj, &v0->billboard);
    MapObject_SetFacingVector(mapObj, &v1);
}

void ov01_021F7DFC(LocalMapObject *mapObj) {
    MapObjectBillboardWorkA *v0 = (MapObjectBillboardWorkA *)sub_0205F40C(mapObj);

    if (v0->billboard != 0L) {
        ov01_021F9610(v0->billboard, &v0->animState);
    }

    ov01_021F95A8(mapObj, &v0->billboard);
    MapObject_SetFlagsBits(mapObj, MAPOBJECTFLAG_UNK21);
}
