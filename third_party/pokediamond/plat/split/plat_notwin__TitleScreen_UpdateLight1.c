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

void TitleScreen_UpdateLight1(TitleScreen *titleScreen)
{
    switch (titleScreen->light1State) {
    case LIGHT1_STATE_DEFAULT:
        titleScreen->light1Brightness = LIGHT1_BRIGHTNESS_MIN;
        titleScreen->light1State = LIGHT1_STATE_IDLE;
        break;
    case LIGHT1_STATE_IDLE:
        break;
    case LIGHT1_STATE_BRIGHTEN:
        titleScreen->light1Brightness += LIGHT1_BRIGHTNESS_STEP;

        if (titleScreen->light1Brightness >= LIGHT1_BRIGHTNESS_MAX) {
            titleScreen->light1Brightness = LIGHT1_BRIGHTNESS_MAX;
            titleScreen->light1State = LIGHT1_STATE_IDLE;
        }
        break;
    case LIGHT1_STATE_DARKEN:
        titleScreen->light1Brightness -= LIGHT1_BRIGHTNESS_STEP;

        if (titleScreen->light1Brightness <= LIGHT1_BRIGHTNESS_MIN) {
            titleScreen->light1Brightness = LIGHT1_BRIGHTNESS_MIN;
            titleScreen->light1State = LIGHT1_STATE_IDLE;
        }
        break;
    }

    NNS_G3dGlbLightColor(GX_LIGHTID_1, LIGHT_COLOR(titleScreen->light1Brightness, titleScreen->light1Brightness, titleScreen->light1Brightness));
}


void TitleScreen_InitCoordinates(TitleScreen *titleScreen)
{
    if (gGameVersion == VERSION_DIAMOND) {
        titleScreen->titleCamStartPos.x = 0;
        titleScreen->titleCamStartPos.y = 0x41000;
        titleScreen->titleCamStartPos.z = 0x48000;
        titleScreen->titleCamEndPos.x = 0xC3000;
        titleScreen->titleCamEndPos.y = 0x20000;
        titleScreen->titleCamEndPos.z = 0xF6000;
        titleScreen->titleCamStartTarget.x = 0;
        titleScreen->titleCamStartTarget.y = 0x5A000;
        titleScreen->titleCamStartTarget.z = 0;
        titleScreen->titleCamEndTarget.x = -0x2000;
        titleScreen->titleCamEndTarget.y = 0x7C000;
        titleScreen->titleCamEndTarget.z = -0x26000;
        titleScreen->light0Dir.x = -0x91D;
        titleScreen->light0Dir.y = 0xA2B;
        titleScreen->light0Dir.z = -0x857;
        titleScreen->light1Dir.x = -0x8DB;
        titleScreen->light1Dir.y = 0x7A1;
        titleScreen->light1Dir.z = -0xAED;
        titleScreen->titleCamStep = FX32_CONST(3);
    } else {
        titleScreen->titleCamStartPos.x = -0x41000;
        titleScreen->titleCamStartPos.y = 0x29000;
        titleScreen->titleCamStartPos.z = 0x13000;
        titleScreen->titleCamEndPos.x = -0x94000;
        titleScreen->titleCamEndPos.y = 0x3A000;
        titleScreen->titleCamEndPos.z = 0xBE000;
        titleScreen->titleCamStartTarget.x = 0;
        titleScreen->titleCamStartTarget.y = 0xB000;
        titleScreen->titleCamStartTarget.z = 0x12000;
        titleScreen->titleCamEndTarget.x = 0x8000;
        titleScreen->titleCamEndTarget.y = -0x5000;
        titleScreen->titleCamEndTarget.z = 0x1000;
        titleScreen->light0Dir.x = 0x653;
        titleScreen->light0Dir.y = -0x8E4;
        titleScreen->light0Dir.z = -0x8F8;
        titleScreen->light1Dir.x = 0x91B;
        titleScreen->light1Dir.y = -0x49F;
        titleScreen->light1Dir.z = 0xC50;
        titleScreen->titleCamStep = FX32_CONST(3);
    }

    VecFx32 light0Dir;
    VEC_Subtract(&titleScreen->titleCamEndTarget, &titleScreen->titleCamEndPos, &light0Dir);

    VecFx32 normalized;
    VEC_Normalize(&light0Dir, &normalized);

    titleScreen->light0Dir.x = normalized.x;
    titleScreen->light0Dir.y = normalized.y;
    titleScreen->light0Dir.z = normalized.z;
}

void TitleScreen_SetVRAMBanks(void);

void TitleScreen_Load3DGfx(TitleScreenGraphics *gfx, int giratinaModel, int giratinaTexAnim, enum HeapID heapID);

void TitleScreen_Release3DGfx(TitleScreenGraphics *gfx);

void TitleScreen_Render(TitleScreenGraphics *gfx);
