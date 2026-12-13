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

static void MapPropManager_InitRenderObj(const int modelID, AreaDataManager *const areaDataManager, NNSG3dRenderObj *renderObj, NNSG3dResMdl **model);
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

void MapPropManager_Render(const VecFx32 *positionOffset, const AreaDataManager *areaDataManager, const BOOL applyAttrsToModel, ModelAttributes *const modelAttrs, MapPropManager *mapPropManager)
{
    VecFx32 position;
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

    for (int i = 0; i < MAX_LOADED_MAP_PROPS; i++) {
        MapProp *loadedProp = &mapPropManager->loadedProps[i];

        if (loadedProp->loaded != FALSE) {
            if (loadedProp->hidden) {
                continue;
            }

            position = loadedProp->position;
            position.x += positionOffset->x;
            position.z += positionOffset->z;

            if (GFXBoxTest_IsModelInView(loadedProp->model, &position, &rotationMatrix, &loadedProp->scale)) {
                const MapPropMaterialShape *propMatShp = AreaDataManager_GetMapPropMaterialShape(areaDataManager);
                u16 propMatShpIDsCount;

                if (applyAttrsToModel == TRUE) {
                    ModelAttributes_ApplyToModel(
                        modelAttrs,
                        loadedProp->model,
                        MODEL_LIGHT_VECTOR_1 | MODEL_LIGHT_VECTOR_2 | MODEL_LIGHT_COLOR_1 | MODEL_LIGHT_COLOR_2 | MODEL_DIFFUSE_REFLECT_COLOR | MODEL_AMBIENT_REFLECT_COLOR | MODEL_SPECULAR_REFLECT_COLOR | MODEL_EMISSION_COLOR);
                }

                MapProp_GetMaterialShapeIDsCount(loadedProp->modelID, propMatShp, &propMatShpIDsCount);

                if (propMatShpIDsCount == 0) {
                    Easy3D_DrawRenderObj(&loadedProp->renderObj, &position, &rotationMatrix, &loadedProp->scale);
                } else {
                    MapPropManager_RenderUsing1Mat1Shp(loadedProp->model, &position, &rotationMatrix, &loadedProp->scale, propMatShp, loadedProp->modelID);
                }
            }
        }
    }
}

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
