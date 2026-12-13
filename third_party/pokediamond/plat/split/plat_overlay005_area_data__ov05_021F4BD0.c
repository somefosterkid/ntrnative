#include "overlay005/area_data.h"

#include <nitro.h>
#include <string.h>

#include "constants/graphics.h"
#include "constants/heap.h"

#include "overlay005/map_prop_animation.h"
#include "overlay005/map_prop_material_shape.h"

#include "easy3d.h"
#include "heap.h"
#include "narc.h"

extern const GXRgb sIndoorsEdgeMarkings[8];

extern const GXRgb sOutdoorsEdgeMarkings[8];

void AreaData_StripTextureData(void *resourceFile, NNSG3dResTex *texture);

AreaDataManager *AreaDataManager_Alloc(const int areaDataArchiveID, MapPropAnimationManager *mapPropAnimMan);

void AreaDataManager_Load(AreaDataManager *areaDataManager);

NNSG3dResFileHeader **AreaDataManager_GetMapPropModelFile(const int mapPropModelID, AreaDataManager *const areaDataManager)
{
    GF_ASSERT(areaDataManager != NULL);

    if (areaDataManager->mapPropModelFiles[mapPropModelID] == NULL) {
        // Return the dummy box model if the requested one is not loaded
        GF_ASSERT(areaDataManager->mapPropModelFiles[0] != NULL);
        return &areaDataManager->mapPropModelFiles[0];
    }

    return &areaDataManager->mapPropModelFiles[mapPropModelID];
}

void AreaDataManager_Free(AreaDataManager **areaDataManager);

NNSG3dResTex *AreaDataManager_GetMapTexture(const AreaDataManager *areaDataManager);

NNSG3dResTex *AreaDataManager_GetMapPropTexture(const AreaDataManager *areaDataManager);

const MapPropMaterialShape *AreaDataManager_GetMapPropMaterialShape(const AreaDataManager *areaDataManager);

BOOL AreaDataManager_IsOutdoorsLighting(const AreaDataManager *areaDataManager);

u8 AreaDataManager_GetAreaLightArchiveID(const AreaDataManager *areaDataManager);

int AreaDataManager_GetMapPropModelID(const AreaDataManager *areaDataManager, const int index);

BOOL AreaDataManager_HasMapPropModelFile(const AreaDataManager *areaDataManager, const int mapPropModelID);
