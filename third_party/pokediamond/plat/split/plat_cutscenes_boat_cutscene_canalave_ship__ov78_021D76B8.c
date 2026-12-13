#include <nitro.h>
#include <string.h>

#include "cutscenes/boat_cutscene.h"
#include "overlay009/camera_configuration.h"

#include "camera.h"
#include "easy3d.h"
#include "gx_layers.h"
#include "heap.h"
#include "narc.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"
#include "unk_0202419C.h"
#include "unk_0208C098.h"

#define BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS 4

typedef struct BoatCutscene_CanalaveShip {
    Camera *camera;
    NNSG3dRenderObj renderObj;
    NNSG3dResMdl *model;
    NNSG3dResFileHeader *modelFile;
    void *animationFiles[BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS];
    NNSFndAllocator allocator;
    NNSG3dAnmObj *anmObjs[BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS];
    VecFx32 unused;
    u8 travelDir;
    u8 firstAnimationFinished;
} BoatCutscene_CanalaveShip;

typedef struct BoatCutscene_CanalaveShip_NarcMemberIndexes {
    u16 modelMemberIndex;
    u16 animationMemberIndexes[BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS];
} BoatCutscene_CanalaveShip_NarcMemberIndexes;

void BoatCutscene_CanalaveShip_Init3D(void);
void BoatCutscene_CanalaveShip_SetGXBanks(void);
void BoatCutscene_CanalaveShip_LoadAnimations(BoatCutscene_CanalaveShip *cutsceneData);

extern const CameraConfiguration cameraConfig;

extern const GXRgb edgeColorTable[8];

extern BoatCutscene_CanalaveShip_NarcMemberIndexes narcMemberIndexes[4];

BOOL BoatCutscene_CanalaveShip_Init(ApplicationManager *appMan, int *state);

BOOL BoatCutscene_CanalaveShip_Main(ApplicationManager *appMan, int *state);

BOOL BoatCutscene_CanalaveShip_Exit(ApplicationManager *appMan, int *state)
{
    u8 animIndex;
    BoatCutscene_CanalaveShip *cutsceneData = ApplicationManager_Data(appMan);

    for (animIndex = 0; animIndex < BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS; animIndex++) {
        NNS_G3dFreeAnmObj(&cutsceneData->allocator, cutsceneData->anmObjs[animIndex]);
        Heap_Free(cutsceneData->animationFiles[animIndex]);
    }

    Heap_Free(cutsceneData->modelFile);
    Camera_Delete(cutsceneData->camera);
    ApplicationManager_FreeData(appMan);
    Easy3D_Shutdown();
    Heap_Destroy(HEAP_ID_BOAT_CUTSCENE);

    return TRUE;
}

void BoatCutscene_CanalaveShip_Init3D(void)
{
    SetVBlankCallback(NULL, NULL);
    DisableHBlank();
    GXLayers_DisableEngineALayers();
    GXLayers_DisableEngineBLayers();

    GX_SetVisiblePlane(0);
    GXS_SetVisiblePlane(0);

    BoatCutscene_CanalaveShip_SetGXBanks();
    Easy3D_Init(HEAP_ID_BOAT_CUTSCENE);

    G3X_EdgeMarking(TRUE);
    G3X_SetEdgeColorTable(edgeColorTable);

    GXLayers_SwapDisplay();
}

void BoatCutscene_CanalaveShip_SetGXBanks(void);

void BoatCutscene_CanalaveShip_LoadAnimations(BoatCutscene_CanalaveShip *cutsceneData);
