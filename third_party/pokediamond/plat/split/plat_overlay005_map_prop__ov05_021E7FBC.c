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

u8 MapPropManager_LoadOne(MapPropManager *mapPropManager, AreaDataManager *const areaDataManager, const int modelID, const VecFx32 *position, const VecFx32 *rotation, MapPropAnimationManager *mapPropAnimMan)
{
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };

    for (u8 i = 0; i < MAX_LOADED_MAP_PROPS; i++) {
        MapProp *loadedProp = &mapPropManager->loadedProps[i];

        if (loadedProp->loaded == FALSE) {
            loadedProp->loaded = TRUE;
            loadedProp->position = (*position);

            if (rotation != NULL) {
                loadedProp->applyRotation = TRUE;
                loadedProp->rotation = (*rotation);
            } else {
                loadedProp->applyRotation = FALSE;
            }

            loadedProp->scale = scale;
            loadedProp->modelID = modelID;

            MapPropManager_InitRenderObj(loadedProp->modelID, areaDataManager, &loadedProp->renderObj, &loadedProp->model);
            MapPropAnimationManager_AddAnimationToRenderObj(loadedProp->modelID, 0, FALSE, &loadedProp->renderObj, mapPropAnimMan);

            return i;
        }
    }

    GF_ASSERT(FALSE);
    return MAX_LOADED_MAP_PROPS;
}

void MapPropManager_Render2(MapPropManager *mapPropManager, AreaDataManager *const areaDataManager)
{
    MtxFx33 rotationMatrix = {
        FX32_ONE,
        0,
        0,
        0,
        FX32_ONE,
        0,
        0,
        0,
        FX32_ONE,
    };

    for (u8 i = 0; i < MAX_LOADED_MAP_PROPS; i++) {
        MapProp *loadedProp = &mapPropManager->loadedProps[i];

        if (loadedProp->loaded) {
            if (loadedProp->hidden) {
                continue;
            }

            const MapPropMaterialShape *propMatShp = AreaDataManager_GetMapPropMaterialShape(areaDataManager);
            u16 propMatShpIDsCount;

            MapProp_GetMaterialShapeIDsCount(loadedProp->modelID, propMatShp, &propMatShpIDsCount);

            if (loadedProp->applyRotation) {
                MTX_Rot33Vec(&rotationMatrix, &loadedProp->rotation);
            }

            if (propMatShpIDsCount == 0) {
                Easy3D_DrawRenderObj(&loadedProp->renderObj, &loadedProp->position, &rotationMatrix, &loadedProp->scale);
            } else {
                MapPropManager_RenderUsing1Mat1Shp(loadedProp->model, &loadedProp->position, &rotationMatrix, &loadedProp->scale, propMatShp, loadedProp->modelID);
            }
        }
    }
}
