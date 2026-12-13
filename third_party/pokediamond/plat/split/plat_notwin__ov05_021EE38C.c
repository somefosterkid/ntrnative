/* ov05_021EE38C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/defs.h"
#include "constants/field/map.h"
#include "constants/quadrant.h"
#include "map_matrix.h"
#include "narc.h"
#include "nitro/fx/fx.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/kernel.h"
#include "overlay005/area_data.h"
#include "overlay005/area_light.h"
#include "overlay005/bdhc.h"
#include "overlay005/land_data.h"
#include "overlay005/loaded_map_buffers.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "sys_task_manager.h"

#include "../notwin/ov05_021EE2A4.h"

void LandDataHeader_Load(NARC *landDataNARC, const int landDataID, LandDataHeader *landDataHeader);
NNSG3dResMdl *LandDataManager_LoadMapModel(NARC *landDataNARC, const int mapModelFileSize, NNSG3dRenderObj *mapRenderObj, NNSG3dResFileHeader **mapModelFile, NNSG3dResTex *mapTexture);

void ov05_021EE38C(const int mapMatrixIndex, const u8 loadedMapIndex, AreaDataManager *const areaDataMan, const MapMatrix *mapMatrix, const int mapMatrixWidth, const int mapMatrixHeight, const BOOL isOutdoorsLighting, LandDataManager *landDataMan)
{
    if (mapMatrixIndex < 0 || mapMatrixIndex >= mapMatrixWidth * mapMatrixHeight) {
        return;
    }

    int landDataID = MapMatrix_GetLandDataIDByIndex(mapMatrixIndex, mapMatrix);
    if (landDataID == INVALID_LAND_DATA_ID) {
        return;
    }

    LandDataHeader landDataHeader;
    LandDataHeader_Load(landDataMan->landDataNARC, landDataID, &landDataHeader);

    /* D/P reads the terrain attributes into a discarded stack buffer */
    u16 terrainAttributes[TERRAIN_ATTRIBUTES_COUNT];
    NARC_ReadFile(landDataMan->landDataNARC, sizeof(terrainAttributes), terrainAttributes);

    MapPropManager_Load(landDataMan->landDataNARC, landDataHeader.mapPropsSize, areaDataMan, landDataMan->loadedMaps[loadedMapIndex]->mapPropManager, landDataMan->mapPropAnimMan);

    NNSG3dResMdl *mapModel = LandDataManager_LoadMapModel(landDataMan->landDataNARC, landDataHeader.mapModelSize, &landDataMan->loadedMaps[loadedMapIndex]->mapRenderObj, &landDataMan->loadedMaps[loadedMapIndex]->mapModelFile, AreaDataManager_GetMapTexture(areaDataMan));

    if (isOutdoorsLighting == TRUE) {
        AreaLight_UseGlobalModelAttributes(mapModel);
    }

    landDataMan->loadedMaps[loadedMapIndex]->valid = TRUE;
    landDataMan->loadedMaps[loadedMapIndex]->mapMatrixIndex = mapMatrixIndex;
}
