/* BoatCutscene_CanalaveShip_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "camera.h"
#include "constants/heap.h"
#include "cutscenes/boat_cutscene.h"
#include "heap.h"
#include "nitro/fx/fx.h"
#include "nnsys/fnd/allocator.h"
#include "nnsys/g3d/binres/res_struct.h"
#include "nnsys/g3d/glbstate.h"
#include "nnsys/g3d/kernel.h"
#include "overlay_manager.h"
#include "struct_defs/species.h"
#include "unk_0208C098.h"

#include "../notwin/overlay_78.h"

void BoatCutscene_CanalaveShip_Init3D(void);
void BoatCutscene_CanalaveShip_LoadAnimations(BoatCutscene_CanalaveShip *cutsceneData);
extern const CameraAngle ov78_021D789C;

BOOL BoatCutscene_CanalaveShip_Init(ApplicationManager *appMan, int *state)
{
    u8 lightID;
    BoatCutscene_CanalaveShip *cutsceneData;
    BoatTravelCutscene *taskEnv;

    Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_BOAT_CUTSCENE, BOAT_TRAVEL_CUTSCENE_HEAP_SIZE);

    cutsceneData = ApplicationManager_NewData(appMan, sizeof(BoatCutscene_CanalaveShip), HEAP_ID_BOAT_CUTSCENE);
    memset(cutsceneData, 0, sizeof(BoatCutscene_CanalaveShip));

    taskEnv = ApplicationManager_Args(appMan);

    cutsceneData->travelDir = taskEnv->travelDir;
    cutsceneData->firstAnimationFinished = FALSE;
    cutsceneData->camera = Camera_Alloc(HEAP_ID_BOAT_CUTSCENE);

    BoatCutscene_CanalaveShip_Init3D();
    BoatCutscene_CanalaveShip_LoadAnimations(cutsceneData);

    VecFx32 cameraTarget = { 0, 0, 0 };

    Camera_InitWithTarget(&cameraTarget, BOAT_TRAVEL_CUTSCENE_CAMERA_BASE_DISTANCE, &ov78_021D789C, BOAT_TRAVEL_CUTSCENE_CAMERA_BASE_FOVY, BOAT_TRAVEL_CUTSCENE_CAMERA_BASE_PROJECTION_MTX, FALSE, cutsceneData->camera);
    Camera_SetAsActive(cutsceneData->camera);

    for (lightID = 0; lightID < BOAT_TRAVEL_CUTSCENE_NUM_LIGHTS; lightID++) {
        NNS_G3dGlbLightVector(lightID, taskEnv->areaModelAttrs->lightVectors[lightID].x, taskEnv->areaModelAttrs->lightVectors[lightID].y, taskEnv->areaModelAttrs->lightVectors[lightID].z);
        NNS_G3dGlbLightColor(lightID, taskEnv->areaModelAttrs->lightColors[lightID]);
    }

    NNS_G3dGlbMaterialColorDiffAmb(taskEnv->areaModelAttrs->diffuseReflectColor, taskEnv->areaModelAttrs->ambientReflectColor, taskEnv->areaModelAttrs->setDiffuseColorAsVertexColor);
    NNS_G3dGlbMaterialColorSpecEmi(taskEnv->areaModelAttrs->specularReflectColor, taskEnv->areaModelAttrs->emissionColor, taskEnv->areaModelAttrs->enableSpecularReflectShininessTable);
    NNS_G3dGlbPolygonAttr(taskEnv->areaModelAttrs->enabledLightsMask, taskEnv->areaModelAttrs->polygonMode, taskEnv->areaModelAttrs->cullMode, taskEnv->areaModelAttrs->polygonID, taskEnv->areaModelAttrs->alpha, taskEnv->areaModelAttrs->miscFlags);

    App_StartScreenFade(FALSE, HEAP_ID_BOAT_CUTSCENE);
    return TRUE;
}
