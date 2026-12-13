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

static void BoatCutscene_CanalaveShip_Init3D(void);
static void BoatCutscene_CanalaveShip_SetGXBanks(void);
static void BoatCutscene_CanalaveShip_LoadAnimations(BoatCutscene_CanalaveShip *cutsceneData);

extern const CameraConfiguration cameraConfig;

extern const GXRgb edgeColorTable[8];

extern BoatCutscene_CanalaveShip_NarcMemberIndexes narcMemberIndexes[4];

BOOL BoatCutscene_CanalaveShip_Init(ApplicationManager *appMan, int *state);

BOOL BoatCutscene_CanalaveShip_Main(ApplicationManager *appMan, int *state)
{
    u8 animIndex;
    BOOL unused;
    MtxFx33 rotation = {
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
    VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
    VecFx32 position = { 0, 0, 0 };
    BoatCutscene_CanalaveShip *cutsceneData = ApplicationManager_Data(appMan);

    switch (*state) {
    case BOAT_TRAVEL_CUTSCENE_STATE_SFX:
        Sound_PlayEffect(SEQ_SE_DP_SHIP01_sseq);
        (*state)++;
        break;
    case BOAT_TRAVEL_CUTSCENE_STATE_FADE_OUT:
        if (!cutsceneData->firstAnimationFinished) {
            if (cutsceneData->anmObjs[0]->frame + FX32_ONE == NNS_G3dAnmObjGetNumFrame(cutsceneData->anmObjs[0])) {
                cutsceneData->firstAnimationFinished = TRUE;
                App_StartScreenFade(TRUE, HEAP_ID_BOAT_CUTSCENE);
            }
        } else {
            if (IsScreenFadeDone()) {
                return TRUE;
            }
        }
    }

    for (animIndex = 0; animIndex < BOAT_TRAVEL_CUTSCENE_NUM_ANIMATIONS; animIndex++) {
        if (cutsceneData->anmObjs[animIndex]->frame + FX32_ONE < NNS_G3dAnmObjGetNumFrame(cutsceneData->anmObjs[animIndex])) {
            cutsceneData->anmObjs[animIndex]->frame += FX32_ONE;
        }
    }

    G3_ResetG3X();
    Camera_ComputeViewMatrix();
    Easy3D_DrawRenderObj(&cutsceneData->renderObj, &position, &rotation, &scale);
    G3_RequestSwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_W);

    return FALSE;
}

BOOL BoatCutscene_CanalaveShip_Exit(ApplicationManager *appMan, int *state);

void BoatCutscene_CanalaveShip_Init3D(void);

void BoatCutscene_CanalaveShip_SetGXBanks(void);

void BoatCutscene_CanalaveShip_LoadAnimations(BoatCutscene_CanalaveShip *cutsceneData);
