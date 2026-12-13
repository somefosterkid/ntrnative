#include "applications/title_screen.h"

#include <nitro/gx/g3.h>
#include <nitro/types.h>

#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/species.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "camera.h"
#include "easy3d.h"
#include "easy3d_object.h"
#include "font.h"
#include "fx_util.h"
#include "g3d_pipeline.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "unk_0202419C.h"

#include "res/graphics/title_screen/titledemo.naix"
#include "res/text/bank/title_screen.h"

FS_EXTERN_OVERLAY(game_opening);
FS_EXTERN_OVERLAY(main_menu);
FS_EXTERN_OVERLAY(d_startmenu);

#define LIGHT_COLOR(r, g, b) ((((r) << 0) & GX_RGB_R_MASK) | (((g) << 5) & GX_RGB_G_MASK) | (((b) << 10) & GX_RGB_B_MASK))
#define ANGLE(angle)         FX_DEG_TO_IDX(FX32_CONST(angle))

#define TITLE_SCREEN_LAYER_GIRATINA    BG_LAYER_MAIN_0
#define TITLE_SCREEN_LAYER_COPYRIGHT   BG_LAYER_MAIN_1
#define TITLE_SCREEN_LAYER_GIRATINA_BG BG_LAYER_MAIN_3
#define TITLE_SCREEN_LAYER_PRESS_START BG_LAYER_SUB_0
#define TITLE_SCREEN_LAYER_LOGO_BG_2   BG_LAYER_SUB_1
#define TITLE_SCREEN_LAYER_LOGO        BG_LAYER_SUB_2
#define TITLE_SCREEN_LAYER_LOGO_BG     BG_LAYER_SUB_3

#define TITLE_CAM_MOVE_IN_FRAMES            60 // How long the title camera takes to move in
#define TITLE_SCREEN_INPUT_DISABLE_FRAMES   30 // How long the inputs are disabled for after the intro
#define TITLE_SCREEN_REPLAY_OPENING_FRAMES  900 // After how long the opening cutscene is replayed
#define TITLE_SCREEN_EXIT_FADE_DELAY_FRAMES 10 // After how long the title screen is faded out after pressing Start

#define LIGHT1_BRIGHTNESS_MIN  5
#define LIGHT1_BRIGHTNESS_MAX  31
#define LIGHT1_BRIGHTNESS_STEP 2

#define INTRO_CAM_PITCH_START ANGLE(319.94)
#define INTRO_CAM_PITCH_END   ANGLE(270.094)

// These angles are divided by 256 before being passed to Camera_AdjustFOV.
// The actual angles are denoted in the comments below.
#define INTRO_CAM_FOV_STEP_START  ANGLE(168.75) // Actually ~0.66°
#define INTRO_CAM_FOV_STEP_REDUCE ANGLE(3.516) // Actually ~0.0137°
#define INTRO_CAM_FOV_STEP_MIN    ANGLE(22.5) // Actually ~0.088°

enum TitleScreenAppState {
    TITLE_SCREEN_APP_STATE_INIT_RESOURCES,
    TITLE_SCREEN_APP_STATE_SHOW_INTRO,
    TITLE_SCREEN_APP_STATE_INIT_SOUND,
    TITLE_SCREEN_APP_STATE_MAIN,
    TITLE_SCREEN_APP_STATE_EXIT_NORMAL,
    TITLE_SCREEN_APP_STATE_EXIT_REPLAY_OPENING,
    TITLE_SCREEN_APP_STATE_CLEANUP,
};

enum TitleScreenIntroState {
    INTRO_STATE_FADE_FROM_BLACK = 0,
    INTRO_STATE_WAIT_FOR_FADE,
    INTRO_STATE_WAIT_AND_FADE_TO_WHITE,
    INTRO_STATE_WAIT_AND_FADE_FROM_WHITE,
    INTRO_STATE_RESET_COUNTER,
    INTRO_STATE_WAIT_AND_FADE_TO_WHITE_2,
    INTRO_STATE_WAIT_AND_FADE_MAIN_FROM_WHITE,
    INTRO_STATE_FADE_MAIN_FROM_BLACK,
    INTRO_STATE_WAIT_FOR_DELAY,
    INTRO_STATE_MOVE_IN_TITLE_CAMERA,
    INTRO_STATE_WAIT_FOR_DELAY_AND_FADE,
};

enum TitleScreenMainState {
    MAIN_STATE_CONFIGURE_BGS = 0,
    MAIN_STATE_BLINK_TEXT,
};

enum Light1State {
    LIGHT1_STATE_DEFAULT = 0,
    LIGHT1_STATE_IDLE,
    LIGHT1_STATE_BRIGHTEN,
    LIGHT1_STATE_DARKEN,
};

enum GiratinaFaceState {
    GIRATINA_FACE_STATE_HIDDEN = 0,
    GIRATINA_FACE_STATE_SHOWN,
    GIRATINA_FACE_STATE_DONE,
};

enum GiratinaAnimState {
    GIRATINA_ANIM_STATE_DISABLED = 0, // No animation
    GIRATINA_ANIM_STATE_STOP, // Let the animation run until the end and then stop
    GIRATINA_ANIM_STATE_PLAY, // Play the animation from the start
};

enum TitleScreenRenderState {
    RENDER_STATE_OFF = 0, // No rendering
    RENDER_STATE_DISABLE, // Reset GFX pipeline and disable rendering after
    RENDER_STATE_ENABLE, // Enable rendering
};

enum TitleScreenNextApp {
    NEXT_APP_NONE = 0,
    NEXT_APP_START_MENU,
    NEXT_APP_CLEAR_SAVE_FILE,
    NEXT_APP_REPLAY_OPENING,
};


#include "notwin/ov63_title_screen_dp.h"

void SetMasterBrightnessNeutral(enum DSScreen screen);


extern const ApplicationManagerTemplate Unk_020F8A48;
extern const ApplicationManagerTemplate Unk_020F8AB4;
extern const ApplicationManagerTemplate gOpeningCutsceneAppTemplate;

BOOL TitleScreen_Init(ApplicationManager *appMan, int *state);
BOOL TitleScreen_Main(ApplicationManager *appMan, int *state);
BOOL TitleScreen_Exit(ApplicationManager *appMan, int *state);
void TitleScreen_VBlank(void *param);
void TitleScreen_SetVRAMBanks(void);
void TitleScreen_InitBgs(TitleScreenAppData *appData);
void TitleScreen_ReleaseBgs(TitleScreenAppData *appData);
void TitleScreen_Init3DPipeline(TitleScreenAppData *appData);
void TitleScreen_Free3DPipelineBuffers(TitleScreenAppData *appData);
void TitleScreen_Load3DGfx(TitleScreenGraphics *gfx, int giratinaModel, int giratinaTexAnim, enum HeapID heapID);
void TitleScreen_Release3DGfx(TitleScreenGraphics *gfx);
void TitleScreen_Render(TitleScreenGraphics *gfx);
BOOL TitleScreen_ShouldSkipIntro(void);
BOOL TitleScreen_LoadGfx(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID);
BOOL TitleScreen_ShowIntro(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID);
BOOL TitleScreen_RenderMain(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID);
BOOL TitleScreen_ReleaseGfx(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID);
void TitleScreen_LoadCutscene3DGfx(TitleScreenGraphics *gfx, enum HeapID heapID);
void TitleScreen_ReleaseIntro3DGfx(TitleScreenGraphics *gfx);
void TitleScreen_RenderIntroGraphics(TitleScreenGraphics *gfx);
void TitleScreen_UpdateIntroCamera(TitleScreen *titleScreen, TitleScreenGraphics *gfx);
void TitleScreen_ShowBlurEffect(BgConfig *bgConfig, enum HeapID heapID);
void EmptyCameraFunction(Camera *camera);
void TitleScreen_Load2DGfx(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen);
void TitleScreen_Release2DGfx(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen);
void TitleScreen_InitCoordinates(TitleScreen *titleScreen);
void TitleScreen_UpdateLight1(TitleScreen *titleScreen);

BOOL TitleScreen_Init(ApplicationManager *appMan, int *unused);

BOOL TitleScreen_Main(ApplicationManager *appMan, int *state);

BOOL TitleScreen_Exit(ApplicationManager *appMan, int *state);

void TitleScreen_UpdateLight1(TitleScreen *titleScreen);


void TitleScreen_InitCoordinates(TitleScreen *titleScreen);

void TitleScreen_SetVRAMBanks(void);

void TitleScreen_Load3DGfx(TitleScreenGraphics *gfx, int giratinaModel, int giratinaTexAnim, enum HeapID heapID);

void TitleScreen_Release3DGfx(TitleScreenGraphics *gfx);

void TitleScreen_Render(TitleScreenGraphics *gfx);

extern const u8 gGameVersion;
extern const WindowTemplate ov63_021DB9A0; // sPressStartWindowTemplate

void TitleScreen_Load2DGfx(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen);

void TitleScreen_LoadColorLogo(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen);

void TitleScreen_Release2DGfx(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen);

static inline void ToggleGiratinaLayer(BOOL enable)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG0, enable);
}

static inline void ToggleGiratinaBgLayer(BOOL enable)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG3, enable);
}

static inline void ToggleCopyrightLayer(BOOL enable)
{
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_BG1, enable);
}

static inline void ToggleLogoBgLayer(BOOL enable)
{
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG3, enable);
}

static inline void ToggleLogoLayer(BOOL enable)
{
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG2, enable);
}

static inline void TogglePressStartLayer(BOOL enable)
{
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, enable);
}

static inline void ToggleLogoBg2Layer(BOOL enable)
{
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, enable);
}

BOOL TitleScreen_LoadGfx(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID)
{
    TitleScreen_InitCoordinates(titleScreen);
    TitleScreen_Load2DGfx(bgConfig, heapID, titleScreen);

    if (gGameVersion == VERSION_DIAMOND) {
        TitleScreen_Load3DGfx(&titleScreen->graphics, 6, 19, heapID); // dialga
    } else {
        TitleScreen_Load3DGfx(&titleScreen->graphics, 5, 18, heapID); // palkia
    }

    G3X_AntiAlias(TRUE);
    G3X_AlphaBlend(TRUE);

    titleScreen->titleCamTarget.x = titleScreen->titleCamStartTarget.x;
    titleScreen->titleCamTarget.y = titleScreen->titleCamStartTarget.y;
    titleScreen->titleCamTarget.z = titleScreen->titleCamStartTarget.z;
    titleScreen->titleCamPos.x = titleScreen->titleCamStartPos.x;
    titleScreen->titleCamPos.y = titleScreen->titleCamStartPos.y;
    titleScreen->titleCamPos.z = titleScreen->titleCamStartPos.z;
    titleScreen->graphics.titleCamera = Camera_Alloc(heapID);

    Camera_InitWithTargetAndPosition(
        &titleScreen->titleCamTarget,
        &titleScreen->titleCamPos,
        FX_DEG_TO_IDX(FX32_CONST(15.996)),
        CAMERA_PROJECTION_PERSPECTIVE,
        FALSE,
        titleScreen->graphics.titleCamera);

    Camera_SetClipping(FX32_CONST(0), FX32_CONST(100), titleScreen->graphics.titleCamera);
    Camera_ComputeProjectionMatrix(CAMERA_PROJECTION_PERSPECTIVE, titleScreen->graphics.titleCamera);
    Camera_SetAsActive(titleScreen->graphics.titleCamera);

    NNS_G3dGlbLightVector(GX_LIGHTID_0, titleScreen->light0Dir.x, titleScreen->light0Dir.y, titleScreen->light0Dir.z);
    NNS_G3dGlbLightColor(GX_LIGHTID_0, COLOR_WHITE);
    NNS_G3dGlbLightVector(GX_LIGHTID_1, titleScreen->light1Dir.x, titleScreen->light1Dir.y, titleScreen->light1Dir.z);
    NNS_G3dGlbLightColor(GX_LIGHTID_1, COLOR_WHITE);

    G3X_AntiAlias(TRUE);

    gSystem.whichScreenIs3D = DS_SCREEN_SUB;
    GXLayers_SwapDisplay();

    titleScreen->graphics.renderState = RENDER_STATE_ENABLE;

    return TRUE;
}

BOOL TitleScreen_ShouldSkipIntro(void);

BOOL TitleScreen_ShowIntro(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID)
{
    BOOL done = FALSE;
    BOOL settled;

    if (TitleScreen_ShouldSkipIntro() == TRUE) {
        FinishScreenFade();
        return TRUE;
    }

    switch (titleScreen->state) {
    case INTRO_STATE_FADE_FROM_BLACK:
        ToggleGiratinaLayer(TRUE);
        ToggleGiratinaBgLayer(TRUE);
        ToggleLogoBg2Layer(TRUE);
        titleScreen->light1State = LIGHT1_STATE_DEFAULT;
        titleScreen->delay = 15;
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 15, 3, heapID);
        titleScreen->state = INTRO_STATE_WAIT_FOR_FADE;
        break;
    case INTRO_STATE_WAIT_FOR_FADE:
        if (IsScreenFadeDone() == TRUE) {
            if (titleScreen->delay) {
                titleScreen->delay--;
            } else {
                titleScreen->fadeCount = 2; // Do 2 white flashes
                titleScreen->state = INTRO_STATE_WAIT_AND_FADE_TO_WHITE;
            }
        }
        break;
    case INTRO_STATE_WAIT_AND_FADE_TO_WHITE:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN) == TRUE && BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN) == TRUE) {
            if (titleScreen->fadeCount != 0) {
                BrightnessController_StartTransition(10, BRIGHTNESS_WHITE, BRIGHTNESS_NORMAL, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_MAIN_SCREEN);
                BrightnessController_StartTransition(10, BRIGHTNESS_WHITE, BRIGHTNESS_NORMAL, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_SUB_SCREEN);
                titleScreen->light1State = LIGHT1_STATE_BRIGHTEN;
                titleScreen->fadeCount--;
                titleScreen->state = INTRO_STATE_WAIT_AND_FADE_FROM_WHITE;
            } else {
                titleScreen->fadeCount = 0;
                titleScreen->state = INTRO_STATE_RESET_COUNTER;
            }
        }
        break;
    case INTRO_STATE_WAIT_AND_FADE_FROM_WHITE:
        if (BrightnessController_IsTransitionComplete(BRIGHTNESS_MAIN_SCREEN) == TRUE && BrightnessController_IsTransitionComplete(BRIGHTNESS_SUB_SCREEN) == TRUE) {
            BrightnessController_StartTransition(10, BRIGHTNESS_NORMAL, BRIGHTNESS_WHITE, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_MAIN_SCREEN);
            BrightnessController_StartTransition(10, BRIGHTNESS_NORMAL, BRIGHTNESS_WHITE, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_SUB_SCREEN);
            titleScreen->light1State = LIGHT1_STATE_DARKEN;
            titleScreen->state = INTRO_STATE_WAIT_AND_FADE_TO_WHITE;
        }
        break;
    case INTRO_STATE_RESET_COUNTER:
        if (titleScreen->fadeCount != 0) {
            titleScreen->fadeCount--;
        } else {
            titleScreen->fadeCount = 1;
            titleScreen->state = INTRO_STATE_WAIT_AND_FADE_TO_WHITE_2;
        }
        break;
    case INTRO_STATE_WAIT_AND_FADE_TO_WHITE_2:
        if (IsScreenFadeDone() == TRUE) {
            if (titleScreen->fadeCount) {
                StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_WHITE, 5, 2, heapID);
                titleScreen->light1State = LIGHT1_STATE_BRIGHTEN;
                titleScreen->fadeCount--;
                titleScreen->state = INTRO_STATE_WAIT_AND_FADE_MAIN_FROM_WHITE;
            } else {
                titleScreen->delay = 40;
                titleScreen->state = INTRO_STATE_FADE_MAIN_FROM_BLACK;
            }
        }
        break;
    case INTRO_STATE_WAIT_AND_FADE_MAIN_FROM_WHITE:
        if (IsScreenFadeDone() == TRUE) {
            TitleScreen_LoadColorLogo(bgConfig, heapID, titleScreen);
            StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_WHITE, 16, 3, heapID);
            titleScreen->state = INTRO_STATE_WAIT_AND_FADE_TO_WHITE_2;
        }
        break;
    case INTRO_STATE_FADE_MAIN_FROM_BLACK:
        if (titleScreen->delay) {
            titleScreen->delay--;
            if (titleScreen->delay == 15) {
                titleScreen->graphics.giratinaAnimState = GIRATINA_ANIM_STATE_PLAY;
            }
        } else {
            titleScreen->state = INTRO_STATE_WAIT_FOR_DELAY;
        }
        break;
    case INTRO_STATE_WAIT_FOR_DELAY:
        settled = TRUE;
        if (titleScreen->titleCamTarget.x > titleScreen->titleCamEndTarget.x) {
            if (titleScreen->titleCamTarget.x - titleScreen->titleCamEndTarget.x > titleScreen->titleCamStep) {
                titleScreen->titleCamTarget.x -= titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamTarget.x = titleScreen->titleCamEndTarget.x;
            }
            settled = FALSE;
        } else if (titleScreen->titleCamTarget.x < titleScreen->titleCamEndTarget.x) {
            if (titleScreen->titleCamEndTarget.x - titleScreen->titleCamTarget.x > titleScreen->titleCamStep) {
                titleScreen->titleCamTarget.x += titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamTarget.x = titleScreen->titleCamEndTarget.x;
            }
            settled = FALSE;
        }
        if (titleScreen->titleCamTarget.y > titleScreen->titleCamEndTarget.y) {
            if (titleScreen->titleCamTarget.y - titleScreen->titleCamEndTarget.y > titleScreen->titleCamStep) {
                titleScreen->titleCamTarget.y -= titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamTarget.y = titleScreen->titleCamEndTarget.y;
            }
            settled = FALSE;
        } else if (titleScreen->titleCamTarget.y < titleScreen->titleCamEndTarget.y) {
            if (titleScreen->titleCamEndTarget.y - titleScreen->titleCamTarget.y > titleScreen->titleCamStep) {
                titleScreen->titleCamTarget.y += titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamTarget.y = titleScreen->titleCamEndTarget.y;
            }
            settled = FALSE;
        }
        if (titleScreen->titleCamTarget.z > titleScreen->titleCamEndTarget.z) {
            if (titleScreen->titleCamTarget.z - titleScreen->titleCamEndTarget.z > titleScreen->titleCamStep) {
                titleScreen->titleCamTarget.z -= titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamTarget.z = titleScreen->titleCamEndTarget.z;
            }
            settled = FALSE;
        } else if (titleScreen->titleCamTarget.z < titleScreen->titleCamEndTarget.z) {
            if (titleScreen->titleCamEndTarget.z - titleScreen->titleCamTarget.z > titleScreen->titleCamStep) {
                titleScreen->titleCamTarget.z += titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamTarget.z = titleScreen->titleCamEndTarget.z;
            }
            settled = FALSE;
        }
        if (titleScreen->titleCamPos.x > titleScreen->titleCamEndPos.x) {
            if (titleScreen->titleCamPos.x - titleScreen->titleCamEndPos.x > titleScreen->titleCamStep) {
                titleScreen->titleCamPos.x -= titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamPos.x = titleScreen->titleCamEndPos.x;
            }
            settled = FALSE;
        } else if (titleScreen->titleCamPos.x < titleScreen->titleCamEndPos.x) {
            if (titleScreen->titleCamEndPos.x - titleScreen->titleCamPos.x > titleScreen->titleCamStep) {
                titleScreen->titleCamPos.x += titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamPos.x = titleScreen->titleCamEndPos.x;
            }
            settled = FALSE;
        }
        if (titleScreen->titleCamPos.y > titleScreen->titleCamEndPos.y) {
            if (titleScreen->titleCamPos.y - titleScreen->titleCamEndPos.y > titleScreen->titleCamStep) {
                titleScreen->titleCamPos.y -= titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamPos.y = titleScreen->titleCamEndPos.y;
            }
            settled = FALSE;
        } else if (titleScreen->titleCamPos.y < titleScreen->titleCamEndPos.y) {
            if (titleScreen->titleCamEndPos.y - titleScreen->titleCamPos.y > titleScreen->titleCamStep) {
                titleScreen->titleCamPos.y += titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamPos.y = titleScreen->titleCamEndPos.y;
            }
            settled = FALSE;
        }
        if (titleScreen->titleCamPos.z > titleScreen->titleCamEndPos.z) {
            if (titleScreen->titleCamPos.z - titleScreen->titleCamEndPos.z > titleScreen->titleCamStep) {
                titleScreen->titleCamPos.z -= titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamPos.z = titleScreen->titleCamEndPos.z;
            }
            settled = FALSE;
        } else if (titleScreen->titleCamPos.z < titleScreen->titleCamEndPos.z) {
            if (titleScreen->titleCamEndPos.z - titleScreen->titleCamPos.z > titleScreen->titleCamStep) {
                titleScreen->titleCamPos.z += titleScreen->titleCamStep;
            } else {
                titleScreen->titleCamPos.z = titleScreen->titleCamEndPos.z;
            }
            settled = FALSE;
        }
        Camera_SetTarget(&titleScreen->titleCamTarget, titleScreen->graphics.titleCamera);
        Camera_SetPosition(&titleScreen->titleCamPos, titleScreen->graphics.titleCamera);

        if (settled == TRUE) {
            ToggleLogoLayer(TRUE);
            ToggleLogoBg2Layer(FALSE);
            ToggleCopyrightLayer(TRUE);
            ToggleLogoBgLayer(TRUE);
            titleScreen->delay = 90;
            titleScreen->graphics.giratinaAnimState = GIRATINA_ANIM_STATE_STOP;
            titleScreen->state = INTRO_STATE_MOVE_IN_TITLE_CAMERA;
        }
        break;
    case INTRO_STATE_MOVE_IN_TITLE_CAMERA:
        if (titleScreen->delay) {
            titleScreen->delay--;
        } else {
            done = TRUE;
        }
        break;
    }

    TitleScreen_UpdateLight1(titleScreen);
    TitleScreen_Render(&titleScreen->graphics);

    return done;
}

BOOL TitleScreen_RenderMain(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID)
{
    BOOL result = FALSE;

    switch (titleScreen->state) {
    case MAIN_STATE_CONFIGURE_BGS:
        Camera_SetTarget(&titleScreen->titleCamEndTarget, titleScreen->graphics.titleCamera);
        Camera_SetPosition(&titleScreen->titleCamEndPos, titleScreen->graphics.titleCamera);
        ToggleGiratinaLayer(TRUE);
        ToggleGiratinaBgLayer(TRUE);
        ToggleLogoBgLayer(TRUE);
        ToggleLogoLayer(TRUE);
        ToggleLogoBg2Layer(FALSE);
        ToggleCopyrightLayer(TRUE);
        SetMasterBrightnessNeutral(DS_SCREEN_MAIN);
        SetMasterBrightnessNeutral(DS_SCREEN_SUB);
        BrightnessController_SetScreenBrightness(0, GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_MAIN_SCREEN);
        BrightnessController_SetScreenBrightness(0, GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2, BRIGHTNESS_SUB_SCREEN);
        titleScreen->graphics.giratinaAnimState = GIRATINA_ANIM_STATE_PLAY;
        NNS_G3dGlbLightColor(GX_LIGHTID_1, COLOR_WHITE);
        titleScreen->blinkCounter = 0;
        titleScreen->state = MAIN_STATE_BLINK_TEXT;
        break;
    case MAIN_STATE_BLINK_TEXT:
        if (titleScreen->enableInputs == 1) {
            if (titleScreen->blinkCounter == 0) {
                TogglePressStartLayer(TRUE);
            } else if (titleScreen->blinkCounter == 16) {
                TogglePressStartLayer(FALSE);
            }
        } else {
            TogglePressStartLayer(FALSE);
        }

        titleScreen->blinkCounter++;
        titleScreen->blinkCounter &= 31;
        result = TRUE;
        break;
    }

    TitleScreen_Render(&titleScreen->graphics);
    return result;
}

BOOL TitleScreen_ReleaseGfx(TitleScreen *titleScreen, BgConfig *bgConfig, enum HeapID heapID)
{
    Camera_Delete(titleScreen->graphics.titleCamera);
    TitleScreen_Release3DGfx(&titleScreen->graphics);
    TitleScreen_Release2DGfx(bgConfig, heapID, titleScreen);
    G2_BlendNone();
    G3X_EdgeMarking(FALSE);
    gSystem.whichScreenIs3D = DS_SCREEN_MAIN;
    GXLayers_SwapDisplay();

    return TRUE;
}
