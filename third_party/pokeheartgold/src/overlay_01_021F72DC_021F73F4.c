#include "global.h"

#include "map_object.h"
#include "overlay_01_021F944C.h"

#include "billboard.h"
#include "billboard_gfx_sequence.h"



void ov01_021F73F4(LocalMapObject *mapObj);
void ov01_021F7408(LocalMapObject *mapObj);

void ov01_021F73F4(LocalMapObject *mapObj) {
    MapObjectBillboardWorkA *v0 = (MapObjectBillboardWorkA *)sub_0205F40C(mapObj);
    ov01_021F95A8(mapObj, &v0->billboard);
}

void ov01_021F7408(LocalMapObject *mapObj) {
    MapObjectBillboardWorkA *v0 = (MapObjectBillboardWorkA *)sub_0205F40C(mapObj);

    if (v0->billboard != 0L) {
        ov01_021F9610(v0->billboard, &v0->animState);
    }

    ov01_021F95A8(mapObj, &v0->billboard);
    MapObject_SetFlagsBits(mapObj, MAPOBJECTFLAG_UNK21);
}
