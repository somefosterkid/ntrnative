/* FieldSystem_LoadCanalaveBridgeAnimation: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
// the D/P link names (what each piece's names header does in the decomp)
#define AreaDataManager_GetMapPropTexture ov05_021F4C88
#define FieldSystem_FindLoadedMapPropByModelID sub_0204A9F0

#include <nnsys.h>

#include "field/field_system.h"
#include "global/assert.h"
#include "overlay005/area_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"
#include "terrain_collision_manager.h"

void FieldSystem_LoadCanalaveBridgeAnimation(FieldSystem *fieldSystem)
{
    u8 i;
    int modelIDs[2] = { 31, 32 };
    int tags[2] = { 1, 2 };

    for (i = 0; i < 2; i++) {
        int modelID = modelIDs[i];

        if (FieldSystem_FindLoadedMapPropByModelID(fieldSystem, modelID, NULL, NULL)) {
            NNSG3dResMdl *model;
            NNSG3dResMdlSet *modelSet;
            NNSG3dResFileHeader **modelFile;
            MapProp *mapProp;
            NNSG3dRenderObj *renderObj;
            BOOL mapPropLoaded;

            modelFile = AreaDataManager_GetMapPropModelFile(modelID, fieldSystem->areaDataManager);
            modelSet = NNS_G3dGetMdlSet(*modelFile);
            model = NNS_G3dGetMdlByIdx(modelSet, 0);

            mapPropLoaded = FieldSystem_FindLoadedMapPropByModelID(fieldSystem, modelID, &mapProp, NULL);
            GF_ASSERT(mapPropLoaded);
            renderObj = MapProp_GetRenderObj(mapProp);

            MapPropOneShotAnimationManager_LoadPropAnimations(fieldSystem->mapPropAnimMan, fieldSystem->mapPropOneShotAnimMan, tags[i], modelID, renderObj, model, AreaDataManager_GetMapPropTexture(fieldSystem->areaDataManager), 1, 1, 0);
        } else {
            GF_ASSERT(FALSE);
        }
    }
}
