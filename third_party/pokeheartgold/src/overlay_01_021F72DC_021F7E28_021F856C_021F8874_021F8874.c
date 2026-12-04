#include "global.h"
#include "billboard.h"

typedef struct LocalMapObject LocalMapObject;


fx32 sub_02023F30(const Billboard *billboard);

void MapObject_SetFacingVector(LocalMapObject *mapObj, const VecFx32 *vec);

void ov01_021F8874(LocalMapObject *mapObj, Billboard *param1, int param2);

void ov01_021F8874(LocalMapObject *mapObj, Billboard *param1, int param2) {
    VecFx32 v0 = { 0, 0, 0 };
    int v1 = (sub_02023F30(param1) / FX32_ONE);

    switch (param2) {
    case 0:
        break;
    case 1:
        if (v1 >= 24) {
            v0.z = (FX32_ONE * 6);
        }
        break;
    case 2:
        if (v1 < 40) {
            v0.x = (FX32_ONE * 1);
        } else {
            v0.x = (FX32_ONE * -5);
        }
        break;
    case 3:
        if (v1 < 56) {
            v0.x = (FX32_ONE * -1);
        } else {
            v0.x = (FX32_ONE * 5);
        }
        break;
    }

    MapObject_SetFacingVector(mapObj, &v0);
}
