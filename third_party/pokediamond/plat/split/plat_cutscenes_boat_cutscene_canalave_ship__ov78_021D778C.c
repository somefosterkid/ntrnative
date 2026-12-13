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

BOOL BoatCutscene_CanalaveShip_Exit(ApplicationManager *appMan, int *state);

void BoatCutscene_CanalaveShip_Init3D(void);

void BoatCutscene_CanalaveShip_SetGXBanks(void);

void BoatCutscene_CanalaveShip_LoadAnimations(BoatCutscene_CanalaveShip *cutsceneData)
{
    u8 animIndex;
    NNSG3dResTex *texture;
    void *animation;
    NARC *narc = NARC_ctor(NARC_INDEX_ARC__SHIP_DEMO, HEAP_ID_BOAT_CUTSCENE);
    HeapExp_FndInitAllocator(&cutsceneData->allocator, HEAP_ID_BOAT_CUTSCENE, 4);

    cutsceneData->modelFile = NARC_AllocAndReadWholeMember(narc, narcMemberIndexes[cutsceneData->travelDir].modelMemberIndex, HEAP_ID_BOAT_CUTSCENE);
    Easy3D_InitRenderObjFromResource(&cutsceneData->renderObj, &cutsceneData->model, &cutsceneData->modelFile);
    texture = NNS_G3dGetTex(cutsceneData->modelFile);

    NNS_G3dMdlUseGlbDiff(cutsceneData->model);
    NNS_G3dMdlUseGlbAmb(cutsceneData->model);
    NNS_G3dMdlUseGlbSpec(cutsceneData->model);
    NNS_G3dMdlUseGlbEmi(cutsceneData->model);

    for (animIndex = 0; animIndex < BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS; animIndex++) {
        cutsceneData->animationFiles[animIndex] = NARC_AllocAndReadWholeMember(narc, narcMemberIndexes[cutsceneData->travelDir].animationMemberIndexes[animIndex], HEAP_ID_BOAT_CUTSCENE);
        animation = NNS_G3dGetAnmByIdx(cutsceneData->animationFiles[animIndex], 0);
        cutsceneData->anmObjs[animIndex] = NNS_G3dAllocAnmObj(&cutsceneData->allocator, animation, cutsceneData->model);

        NNS_G3dAnmObjInit(cutsceneData->anmObjs[animIndex], animation, cutsceneData->model, texture);
        NNS_G3dRenderObjAddAnmObj(&cutsceneData->renderObj, cutsceneData->anmObjs[animIndex]);
    }

    NARC_dtor(narc);
}
