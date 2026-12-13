/* HoneyTree_StopShaking: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "global/assert.h"
#include "nnsys/g3d/kernel.h"
#include "overlay005/land_data.h"
#include "overlay005/map_prop.h"
#include "overlay005/map_prop_animation.h"

u8 GetTreeIDFromMapHeaderID(int mapHeaderID);

void HoneyTree_StopShaking(FieldSystem *fieldSystem)
{
    u8 treeId = GetTreeIDFromMapHeaderID(fieldSystem->location->mapHeaderID);
    GF_ASSERT(treeId != NUM_HONEY_TREES);

    if (fieldSystem->unk_A8->trees[treeId].isShaking) {
        MapPropManager *v3;

        u8 v1 = LandDataManager_GetTrackedTargetLoadedMapsQuadrant(fieldSystem->landDataMan);

        LandDataManager_GetLoadedMapPropManager(v1, fieldSystem->landDataMan, &v3);

        MapProp *v2 = MapPropManager_FindLoadedPropByModelID(v3, 26);
        NNSG3dRenderObj *v4 = MapProp_GetRenderObj(v2);

        if (v2 != NULL) {
            MapPropAnimationManager_RemoveAnimationFromRenderObj(fieldSystem->mapPropAnimMan, v4, 26, fieldSystem->unk_A8->trees[treeId].shakeValue);
        }

        fieldSystem->unk_A8->trees[treeId].isShaking = FALSE;
    }
}
