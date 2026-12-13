#include "overlay005/map_prop.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"

#include "overlay005/area_data.h"
#include "overlay005/map_prop_animation.h"
#include "overlay005/map_prop_material_shape.h"
#include "overlay005/model_attributes.h"

#include "easy3d.h"
#include "fx_util.h"
#include "gfx_box_test.h"
#include "heap.h"
#include "narc.h"

void MapPropManager_InitRenderObj(const int modelID, AreaDataManager *const areaDataManager, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model);
void MapPropManager_RenderUsing1Mat1Shp(const NNSG3dResMdl *model, VecFx32 *position, MtxFx33 *rotation, VecFx32 *scale, const MapPropMaterialShape *propMatShp, const int modelID);

typedef struct {
    int modelID;
    VecFx32 position;
    VecFx32 rotation;
    VecFx32 scale;
    int dummy28[2];
} MapPropFile;

MapPropManager *MapPropManager_New(const u8 heapID)
{
    MapPropManager *mapPropManager = Heap_Alloc(heapID, sizeof(MapPropManager));
    MapPropManager_Init(mapPropManager);

    return mapPropManager;
}

void MapPropManager_Free(MapPropManager *mapPropManager)
{
    Heap_Free(mapPropManager);
    mapPropManager = NULL;
}

void MapPropManager_Init(MapPropManager *mapPropManager)
{
    for (u8 i = 0; i < MAX_LOADED_MAP_PROPS; i++) {
        VecFx32 nullVector = { 0, 0, 0 };

        mapPropManager->loadedProps[i].modelID = 0;
        mapPropManager->loadedProps[i].loaded = FALSE;
        mapPropManager->loadedProps[i].hidden = FALSE;
        mapPropManager->loadedProps[i].applyRotation = FALSE;
        mapPropManager->loadedProps[i].position = nullVector;
        mapPropManager->loadedProps[i].rotation = nullVector;
        mapPropManager->loadedProps[i].scale = nullVector;
        mapPropManager->loadedProps[i].model = NULL;
    }
}

void MapPropManager_ClearOne(int index, MapPropManager *mapPropManager)
{
    GF_ASSERT(index < MAX_LOADED_MAP_PROPS);
    VecFx32 nullVector = { 0, 0, 0 };

    mapPropManager->loadedProps[index].modelID = 0;
    mapPropManager->loadedProps[index].loaded = FALSE;
    mapPropManager->loadedProps[index].hidden = FALSE;
    mapPropManager->loadedProps[index].applyRotation = FALSE;
    mapPropManager->loadedProps[index].position = nullVector;
    mapPropManager->loadedProps[index].rotation = nullVector;
    mapPropManager->loadedProps[index].scale = nullVector;
    mapPropManager->loadedProps[index].model = NULL;
}

void MapPropManager_Load(NARC *landDataNARC, const int mapPropFilesSize, AreaDataManager *const areaDataManager, MapPropManager *mapPropManager, MapPropAnimationManager *mapPropAnimMan)
{
    MapPropFile *mapPropFiles = NULL;
    u32 mapPropFilesCount;

    if (mapPropFilesSize != 0) {
        mapPropFiles = Heap_AllocAtEnd(HEAP_ID_FIELD1, mapPropFilesSize);
        NARC_ReadFile(landDataNARC, mapPropFilesSize, mapPropFiles);
        mapPropFilesCount = mapPropFilesSize / sizeof(MapPropFile);
    } else {
        mapPropFilesCount = 0;
    }

    for (int i = 0; i < MAX_LOADED_MAP_PROPS; i++) {
        MapProp *loadedProp = &mapPropManager->loadedProps[i];

        if (i < mapPropFilesCount) {
            loadedProp->modelID = mapPropFiles[i].modelID;
            loadedProp->loaded = TRUE;
            loadedProp->applyRotation = FALSE;
            loadedProp->position = mapPropFiles[i].position;
            loadedProp->rotation = mapPropFiles[i].rotation;
            loadedProp->scale = mapPropFiles[i].scale;

            MapPropManager_InitRenderObj(loadedProp->modelID, areaDataManager, &loadedProp->renderObj, &loadedProp->model);

            if (AreaDataManager_HasMapPropModelFile(areaDataManager, loadedProp->modelID) == FALSE) {
                loadedProp->modelID = 0;
            }

            MapPropAnimationManager_AddAllAnimationsToRenderObj(loadedProp->modelID, &loadedProp->renderObj, mapPropAnimMan);
        } else {
            VecFx32 nullVector = { 0, 0, 0 };

            loadedProp->modelID = 0;
            loadedProp->loaded = FALSE;
            loadedProp->applyRotation = FALSE;
            loadedProp->position = nullVector;
            loadedProp->rotation = nullVector;
            loadedProp->scale = nullVector;
        }
    }

    if (mapPropFiles != NULL) {
        Heap_Free(mapPropFiles);
    }
}

void MapPropManager_Render(const VecFx32 *positionOffset, const AreaDataManager *areaDataManager, const BOOL applyAttrsToModel, ModelAttributes *const modelAttrs, MapPropManager *mapPropManager);

VecFx32 *MapProp_GetRotation(MapProp *mapProp);

VecFx32 MapProp_GetPosition(const MapProp *mapProp);

void MapProp_SetPosition(MapProp *mapProp, const VecFx32 *position);

void MapProp_SetHidden(MapProp *mapProp, const BOOL hidden);

int MapProp_GetModelID(const MapProp *mapProp);

NNSG3dRenderObj *MapProp_GetRenderObj(const MapProp *mapProp);

NNSG3dResMdl *MapProp_GetModel(const MapProp *mapProp);

MapProp *MapPropManager_GetLoadedProp(MapPropManager *mapPropManager, const u8 index);

MapProp *MapPropManager_FindLoadedPropByModelID(MapPropManager *mapPropManager, const int modelID);

MapProp *MapPropManager_GetLoadedPropSafely(MapPropManager *mapPropManager, const int index);

void MapPropManager_InitRenderObj(const int modelID, AreaDataManager *const areaDataManager, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model);

void MapPropManager_RenderUsing1Mat1Shp(const NNSG3dResMdl *model, VecFx32 *position, MtxFx33 *rotation, VecFx32 *scale, const MapPropMaterialShape *propMatShp, const int modelID);

u8 MapPropManager_LoadOne(MapPropManager *mapPropManager, AreaDataManager *const areaDataManager, const int modelID, const VecFx32 *position, const VecFx32 *rotation, MapPropAnimationManager *mapPropAnimMan);

void MapPropManager_Render2(MapPropManager *mapPropManager, AreaDataManager *const areaDataManager);
