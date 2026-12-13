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

MapPropManager *MapPropManager_New(const u8 heapID);

void MapPropManager_Free(MapPropManager *mapPropManager);

void MapPropManager_Init(MapPropManager *mapPropManager);

void MapPropManager_ClearOne(int index, MapPropManager *mapPropManager);

void MapPropManager_Load(NARC *landDataNARC, const int mapPropFilesSize, AreaDataManager *const areaDataManager, MapPropManager *mapPropManager, MapPropAnimationManager *mapPropAnimMan);

void MapPropManager_Render(const VecFx32 *positionOffset, const AreaDataManager *areaDataManager, const BOOL applyAttrsToModel, ModelAttributes *const modelAttrs, MapPropManager *mapPropManager);

VecFx32 *MapProp_GetRotation(MapProp *mapProp)
{
    return &mapProp->rotation;
}

VecFx32 MapProp_GetPosition(const MapProp *mapProp)
{
    return mapProp->position;
}

void MapProp_SetPosition(MapProp *mapProp, const VecFx32 *position)
{
    mapProp->position = *position;
}

void MapProp_SetHidden(MapProp *mapProp, const BOOL hidden)
{
    mapProp->hidden = hidden;
}

int MapProp_GetModelID(const MapProp *mapProp)
{
    return mapProp->modelID;
}

NNSG3dRenderObj *MapProp_GetRenderObj(const MapProp *mapProp)
{
    return &mapProp->renderObj;
}

NNSG3dResMdl *MapProp_GetModel(const MapProp *mapProp)
{
    return mapProp->model;
}

MapProp *MapPropManager_GetLoadedProp(MapPropManager *mapPropManager, const u8 index)
{
    return &mapPropManager->loadedProps[index];
}

MapProp *MapPropManager_FindLoadedPropByModelID(MapPropManager *mapPropManager, const int modelID)
{
    for (int i = 0; i < MAX_LOADED_MAP_PROPS; i++) {
        MapProp *loadedProp = &mapPropManager->loadedProps[i];

        if (loadedProp->modelID == modelID) {
            return loadedProp;
        }
    }

    return NULL;
}

MapProp *MapPropManager_GetLoadedPropSafely(MapPropManager *mapPropManager, const int index)
{
    GF_ASSERT(index < MAX_LOADED_MAP_PROPS);
    MapProp *loadedProp = &mapPropManager->loadedProps[index];
    GF_ASSERT(loadedProp->loaded);

    return loadedProp;
}

void MapPropManager_InitRenderObj(const int modelID, AreaDataManager *const areaDataManager, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model);

void MapPropManager_RenderUsing1Mat1Shp(const NNSG3dResMdl *model, VecFx32 *position, MtxFx33 *rotation, VecFx32 *scale, const MapPropMaterialShape *propMatShp, const int modelID);

u8 MapPropManager_LoadOne(MapPropManager *mapPropManager, AreaDataManager *const areaDataManager, const int modelID, const VecFx32 *position, const VecFx32 *rotation, MapPropAnimationManager *mapPropAnimMan);

void MapPropManager_Render2(MapPropManager *mapPropManager, AreaDataManager *const areaDataManager);
