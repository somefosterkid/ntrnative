#ifndef POKEPLATINUM_NOTWIN_OV63_TITLE_SCREEN_DP_H
#define POKEPLATINUM_NOTWIN_OV63_TITLE_SCREEN_DP_H

#include <nitro.h>
#include <nnsys.h>

#include "constants/heap.h"

#include "bg_window.h"
#include "camera.h"
#include "g3d_pipeline.h"

// D/P title screen (ov63): Platinum's TitleScreen* structs without the Platinum-only
// intro (Giratina face / portal Easy3D objects, skeletal animation, cameras) and the exit fade timer.

typedef struct TitleScreenGraphics {
    int renderState; // enum TitleScreenRenderState
    NNSG3dRenderObj giratinaRenderObj;
    NNSG3dResMdl *giratinaModel;
    NNSG3dResFileHeader *giratinaModelRes;
    void *giratinaTexAnimRes;
    NNSG3dAnmObj *giratinaTexAnim;
    NNSFndAllocator allocator;
    VecFx32 giratinaPos;
    VecFx32 giratinaScale;
    VecFx32 giratinaRot;
    Camera *titleCamera;
    int giratinaAnimState; // enum GiratinaAnimState
} TitleScreenGraphics;

typedef struct TitleScreenUnusedStruct {
    int titleCamStep;
    TitleScreenGraphics unused1;
} TitleScreenUnusedStruct;

typedef struct TitleScreen {
    int state;
    TitleScreenGraphics graphics;
    union {
        u16 delay;
        u16 fadeCount;
        u16 blinkCounter;
    };
    Window pressStartWindow;
    VecFx32 titleCamTarget;
    VecFx32 titleCamPos;
    BOOL enableInputs;
    VecFx32 titleCamStartPos;
    VecFx32 titleCamEndPos;
    VecFx32 titleCamStartTarget;
    VecFx32 titleCamEndTarget;
    VecFx16 light0Dir;
    VecFx16 light1Dir;
    u16 light1Brightness;
    u16 light1State; // enum Light1State
    fx32 titleCamStep;
} TitleScreen;

typedef struct TitleScreenAppData {
    enum HeapID heapID;
    BgConfig *bgConfig;
    G3DPipelineBuffers *buffers;
    TitleScreenUnusedStruct titleCamStep;
    TitleScreen titleScreen;
    u16 nextApp; // enum TitleScreenNextApp
    int inputEnableDelay; // frames the inputs stay disabled after the intro
    int unused1;
    int unused2;
    int titleScreenTimer; // frames the title screen has been shown
} TitleScreenAppData;

#endif // POKEPLATINUM_NOTWIN_OV63_TITLE_SCREEN_DP_H
