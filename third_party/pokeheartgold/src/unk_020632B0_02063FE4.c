#include "global.h"

#include "billboard.h"
#include "billboard_gfx_sequence.h"
#include "overlay_01_021F944C.h"

void *sub_0205F40C(LocalMapObject *mapObj);
void ov01_021F95CC(LocalMapObject *param0, Billboard **param1, int param2);
enum BerryGrowthStage {
    BERRY_GROWTH_STAGE_NONE = 0,
    BERRY_GROWTH_STAGE_PLANTED = 1,
    BERRY_GROWTH_STAGE_SPROUTED = 2,
    BERRY_GROWTH_STAGE_GROWING = 3,
    BERRY_GROWTH_STAGE_BLOOMING = 4,
    BERRY_GROWTH_STAGE_FRUIT = 5,
};
typedef struct BerryPatchGraphics {
    int graphicsResourceID;
    enum BerryGrowthStage lastGrowthStage;
    Billboard *graphicsObject;
    BillboardAnimState graphicsState;
} BerryPatchGraphics;
void MapObject_SetFlagsBits(LocalMapObject *mapObj, u32 flag);
void ov01_021F9610(Billboard *param0, BillboardAnimState *param1);

void sub_02063FE4(LocalMapObject *mapObject);
void sub_02063FFC(LocalMapObject *mapObject);

void sub_02063FE4(LocalMapObject *mapObject) {
    BerryPatchGraphics *graphicsData = sub_0205F40C(mapObject);
    ov01_021F95CC(mapObject, &graphicsData->graphicsObject, graphicsData->graphicsResourceID);
}

void sub_02063FFC(LocalMapObject *mapObject) {
    BerryPatchGraphics *graphicsData = sub_0205F40C(mapObject);

    if (graphicsData->graphicsObject != 0L) {
        ov01_021F9610(graphicsData->graphicsObject, &graphicsData->graphicsState);
    }

    ov01_021F95CC(mapObject, &graphicsData->graphicsObject, graphicsData->graphicsResourceID);
    MapObject_SetFlagsBits(mapObject, (1 << 21));
}
