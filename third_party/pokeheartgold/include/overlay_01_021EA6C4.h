#ifndef POKEHEARTGOLD_OVERLAY_01_021EA6C4_H
#define POKEHEARTGOLD_OVERLAY_01_021EA6C4_H

#include "global.h"
#include "field/area_data.h"

typedef struct MapPropMaterialShapeIDsLocator {
    u16 idsCount;
    u16 idsIndex;
} MapPropMaterialShapeIDsLocator;

typedef struct MapPropMaterialShapeIDs {
    u16 materialID;
    u16 shapeID;
} MapPropMaterialShapeIDs;

BuildModelShapes *ov01_021EA724(void);
void ov01_021EA73C(const char *path, BuildModelShapes *propMatShp);
void ov01_021EA7E0(BuildModelShapes *propMatShp);
void ov01_021EA804(const int modelID, const BuildModelShapes *propMatShp, u16 *idsCount, u16 *idsIndex);
MapPropMaterialShapeIDs const *ov01_021EA81C(const u16 index, const BuildModelShapes *propMatShp);
void ov01_021EA7F8(s32 buildModel, AreaDataManager_Sub8AC *a1, u16 *a2);

#endif // POKEHEARTGOLD_OVERLAY_01_021EA6C4_H
