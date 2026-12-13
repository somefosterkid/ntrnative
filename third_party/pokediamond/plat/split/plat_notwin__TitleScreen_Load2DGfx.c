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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void TitleScreen_UpdateLight1(TitleScreen *titleScreen);


void TitleScreen_InitCoordinates(TitleScreen *titleScreen);

void TitleScreen_SetVRAMBanks(void);

void TitleScreen_Load3DGfx(TitleScreenGraphics *gfx, int giratinaModel, int giratinaTexAnim, enum HeapID heapID);

void TitleScreen_Release3DGfx(TitleScreenGraphics *gfx);

void TitleScreen_Render(TitleScreenGraphics *gfx);

extern const u8 gGameVersion;
extern const WindowTemplate ov63_021DB9A0; // sPressStartWindowTemplate

void TitleScreen_Load2DGfx(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen)
{
    u32 topBorderPal, bottomBorderPal;
    u32 logoTiles, logoPal;

    // Borders
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 7, bgConfig, TITLE_SCREEN_LAYER_LOGO_BG, 0, 0, FALSE, heapID);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 11, bgConfig, TITLE_SCREEN_LAYER_GIRATINA_BG, 0, 0, FALSE, heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 8, bgConfig, TITLE_SCREEN_LAYER_LOGO_BG, 0, 0, FALSE, heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 12, bgConfig, TITLE_SCREEN_LAYER_GIRATINA_BG, 0, 0, FALSE, heapID);

    if (gGameVersion == VERSION_DIAMOND) {
        topBorderPal = 9;
        bottomBorderPal = 13;
    } else {
        topBorderPal = 10;
        bottomBorderPal = 14;
    }
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__TITLEDEMO, topBorderPal, PAL_LOAD_SUB_BG, 0, 0, heapID);
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__TITLEDEMO, bottomBorderPal, PAL_LOAD_MAIN_BG, 0, 0, heapID);

    // Game Logo
    if (gGameVersion == VERSION_DIAMOND) {
        logoTiles = 1;
        logoPal = 2;
    } else {
        logoTiles = 3;
        logoPal = 4;
    }
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, logoTiles, bgConfig, TITLE_SCREEN_LAYER_LOGO, 0, 0, FALSE, heapID);
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__TITLEDEMO, logoPal, PAL_LOAD_SUB_BGEXT, 0x4000, 0, heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 0, bgConfig, TITLE_SCREEN_LAYER_LOGO, 0, 0, FALSE, heapID);

    // Grayscale Pokemon Logo
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, 17, bgConfig, TITLE_SCREEN_LAYER_LOGO_BG_2, 0, 0, FALSE, heapID);
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 16, PAL_LOAD_SUB_BGEXT, 0x2000, 0, heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 15, bgConfig, TITLE_SCREEN_LAYER_LOGO_BG_2, 0, 0, FALSE, heapID);

    // "GAME FREAK Presents"
    Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 15, bgConfig, TITLE_SCREEN_LAYER_COPYRIGHT, 0, 0, FALSE, heapID);
    GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 17, bgConfig, TITLE_SCREEN_LAYER_COPYRIGHT, 0, 0, FALSE, heapID);
    Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__TITLEDEMO, 16, PAL_LOAD_MAIN_BG, PLTT_OFFSET(1), 3 * PALETTE_SIZE_BYTES, heapID);

    Bg_MaskPalette(TITLE_SCREEN_LAYER_GIRATINA, COLOR_BLACK);
    Bg_MaskPalette(TITLE_SCREEN_LAYER_PRESS_START, COLOR_BLACK);

    Bg_ClearTilesRange(TITLE_SCREEN_LAYER_PRESS_START, 32, 0, heapID);

    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, 551, heapID);
    String *buffer = String_Init(64, heapID);

    Window_AddFromTemplate(bgConfig, &titleScreen->pressStartWindow, &ov63_021DB9A0);
    Window_FillRectWithColor(&titleScreen->pressStartWindow, 0, 0, 0, TILES_TO_PIXELS(28), TILES_TO_PIXELS(2));
    MessageLoader_GetString(msgLoader, 0, buffer);

    u32 xpos = Font_CalcCenterAlignment(FONT_SYSTEM, buffer, 1, titleScreen->pressStartWindow.width * TILE_HEIGHT_PIXELS);

    Text_AddPrinterWithParamsColorAndSpacing(&titleScreen->pressStartWindow, FONT_SYSTEM, buffer, xpos, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 1, 0), 1, 0, NULL);

    String_Free(buffer);
    MessageLoader_Free(msgLoader);

    u16 letterColor = GX_RGB(21, 0, 0);
    u16 shadowColor = GX_RGB(21, 0, 0);
    Bg_LoadPalette(TITLE_SCREEN_LAYER_PRESS_START, &letterColor, sizeof(u16), PLTT_OFFSET(2) + 1 * sizeof(u16));
    Bg_LoadPalette(TITLE_SCREEN_LAYER_PRESS_START, &shadowColor, sizeof(u16), PLTT_OFFSET(2) + 2 * sizeof(u16));
}

void TitleScreen_LoadColorLogo(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen)
{
    u32 tiles, pal, tilemap;

    if (titleScreen->delay == 0) {
        if (gGameVersion == VERSION_DIAMOND) {
            tiles = 11;
            pal = 10;
            tilemap = 12;
        } else {
            tiles = 8;
            pal = 7;
            tilemap = 9;
        }
        Graphics_LoadTilesToBgLayer(NARC_INDEX_DEMO__TITLE__OP_DEMO, tiles, bgConfig, TITLE_SCREEN_LAYER_LOGO_BG_2, 0, 0, FALSE, heapID);
        Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, pal, PAL_LOAD_SUB_BGEXT, 0x2000, 0, heapID);
        GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, tilemap, bgConfig, TITLE_SCREEN_LAYER_LOGO_BG_2, 0, 0, FALSE, heapID);
    }
}

void TitleScreen_Release2DGfx(BgConfig *bgConfig, enum HeapID heapID, TitleScreen *titleScreen)
{
    Window_Remove(&titleScreen->pressStartWindow);
}
