#include "pch/global_pch.h"
#define ApplicationManager_Args OverlayManager_GetField18
#define ApplicationManager_Data OverlayManager_GetData
#define ApplicationManager_NewData OverlayManager_CreateAndGetData
#define BgConfig_New BgConfig_Alloc
#define GXLayers_DisableEngineALayers GfGfx_DisableEngineAPlanes
#define GXLayers_DisableEngineBLayers GfGfx_DisableEngineBPlanes
#define MessageLoader_Init NewMsgDataFromNarc
#define SaveData_GetGameRecords Save_GameStats_Get
#define SaveData_GetOptions Save_PlayerData_GetOptionsAddr
#define SetAutorepeat SetKeyRepeatTimers
#define SetVBlankCallback Main_SetVBlankIntrCB
#define SignatureApp_InitBackgrounds ov58_021D9CFC
#define SignatureApp_SetVRAMBanks ov58_021D9CDC
#define StartScreenFade BeginNormalPaletteFade
#define StringTemplate_Default MessageFormat_New
#include "applications/signature.h"

#include <nitro.h>

#include "generated/game_records.h"
#include "generated/trainer_score_events.h"

#include "assert.h"
#include "bg_window.h"
#include "char_transfer.h"
#include "font.h"
#include "game_options.h"
#include "game_records.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "inlines.h"
#include "math_util.h"
#include "message.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "touch_pad.h"
#include "touch_screen.h"
#include "trainer_case.h"
#include "trainer_case_save_data.h"
#include "unk_02012744.h"
#include "vram_transfer.h"
#include "yes_no_touch_menu.h"

#include "res/graphics/signature_interface/signature_interface.naix"
#include "res/text/bank/drawing.h"

#define SIGNATURE_WINDOW_START_TILE_X 4
#define SIGNATURE_WINDOW_START_TILE_Y 9

#define DONE_BUTTON_WIDTH  8
#define DONE_BUTTON_HEIGHT 2

#define SIGNATURE_BASE_TILE_STANDARD_WINDOW_GRAPHICS (1 + SCROLLING_MESSAGE_BOX_TILE_COUNT)
#define SIGNATURE_BASE_TILE_MESSAGE_WINDOW           (SIGNATURE_BASE_TILE_STANDARD_WINDOW_GRAPHICS + STANDARD_WINDOW_TILE_COUNT)
#define SIGNATURE_BASE_TILE_BUTTON_WINDOW            (1 + SIGNATURE_WIDTH * SIGNATURE_HEIGHT)

#define SIGNATURE_OAM_MAIN_START 0
#define SIGNATURE_OAM_MAIN_COUNT 126
#define SIGNATURE_OAM_SUB_START  0
#define SIGNATURE_OAM_SUB_COUNT  126

#define SIGNATURE_OAM_AFFINE_MAIN_START 0
#define SIGNATURE_OAM_AFFINE_MAIN_COUNT 32
#define SIGNATURE_OAM_AFFINE_SUB_START  0
#define SIGNATURE_OAM_AFFINE_SUB_COUNT  32

enum SignatureAppSubstate {
    SIGNATURE_APP_SUBSTATE_0_UNUSED = 0,
    SIGNATURE_APP_SUBSTATE_MAIN,
    SIGNATURE_APP_SUBSTATE_DONE_PRESSED,
    SIGNATURE_APP_SUBSTATE_CONFIRM_DONE,
    SIGNATURE_APP_SUBSTATE_PROMPT_RESET,
    SIGNATURE_APP_SUBSTATE_OPEN_RESET_MENU,
    SIGNATURE_APP_SUBSTATE_CONFIRM_RESET,
};

enum DoneButtonAnim {
    DONE_BUTTON_ANIM_STATIC = 0,
    DONE_BUTTON_ANIM_PRESSED,
};

void ov58_021D9CB4(void *bgConfig);
void SignatureApp_SetVRAMBanks(void);
void SignatureApp_InitBackgrounds(BgConfig *bgConfig);
void SignatureApp_InitFields(SignatureApp *signatureApp);
void SignatureApp_FreeMenuAndStrings(SignatureApp *signatureApp);
void SignatureApp_TeardownBgs(BgConfig *bgConfig);
void SignatureApp_DrawBackgrounds(SignatureApp *signatureApp);
void SignatureApp_InitCharPlttTransferBuffers(void);
void SignatureApp_LoadButtonSpriteResources(SignatureApp *signatureApp);
void SignatureApp_InitButtonSprite(SignatureApp *signatureApp);
void SignatureApp_InitWindows(SignatureApp *signatureApp, ApplicationManager *appMan);
void SignatureApp_RemoveWindows(SignatureApp *signatureApp);
int SignatureApp_MainLoop(SignatureApp *signatureApp, int state);
int SignatureApp_OpenConfirmDoneMenu(SignatureApp *signatureApp, int state);
int SignatureApp_ConfirmDone(SignatureApp *signatureApp, int state);
int SignatureApp_PrintResetPrompt(SignatureApp *signatureApp, int state);
int SignatureApp_OpenConfirmResetMenu(SignatureApp *signatureApp, int state);
void SignatureApp_DrawSignature(Window *window, SignatureTouchDataBuffer touchData[], PreviousTouchDataBuffer *prevTouchData, BOOL allowWindowUpdate);
void SignatureApp_Dummy2(SignatureApp *unused);
void SignatureApp_GlowEffectUnused(u16 *degrees);
void SignatureApp_Dummy3(Window *unused0, int unused1, TextColor unused2, SignatureApp *unused3);
void SignatureApp_CopyTouchData(SignatureApp *signatureApp);
void SignatureApp_PrintMessage(SignatureApp *signatureApp, int bankEntry);
int SignatureApp_IsPrinterDone(int printerID);
void SignatureApp_AnimateButtonsUnused(Sprite **buttonSprites, int pressedButtonIndex);
void SignatureApp_AnimateDoneButton(Sprite **buttonSprite, BOOL isPressed);
int SignatureApp_ConfirmReset(SignatureApp *signatureApp, int state);
void SignatureApp_ConvertSignature4BppTo1Bpp(u8 *signature1BppOut, u8 *signature4Bpp);
void SignatureApp_HandleDrawingSoundEffects(SignatureApp *signatureApp);
void SignatureApp_PlayDrawingSoundEffect(DrawingState *drawingState);

extern int (*sSubStateFuncs[])(SignatureApp *signatureApp, int state);

enum SignatureAppState {
    SIGNATURE_APP_STATE_INIT = 0,
    SIGNATURE_APP_STATE_FRAME_DELAY,
    SIGNATURE_APP_STATE_WAIT_FOR_FADE = 0,
    SIGNATURE_APP_STATE_MAIN,
    SIGNATURE_APP_STATE_EXIT_AFTER_FADE,
};

BOOL SignatureApp_Init(ApplicationManager *appMan, int *state)
{
    SignatureApp *signatureApp;

    switch (*state) {
    case SIGNATURE_APP_STATE_INIT:
        SetScreenColorBrightness(DS_SCREEN_MAIN, COLOR_BLACK);
        SetScreenColorBrightness(DS_SCREEN_SUB, COLOR_BLACK);
        SetVBlankCallback(NULL, NULL);
        DisableHBlank();
        GXLayers_DisableEngineALayers();
        GXLayers_DisableEngineBLayers();

        GX_SetVisiblePlane(0);
        GXS_SetVisiblePlane(0);

        Heap_Create(HEAP_ID_APPLICATION, HEAP_ID_DRAWING, HEAP_SIZE_DRAWING);

        signatureApp = ApplicationManager_NewData(appMan, sizeof(SignatureApp), HEAP_ID_DRAWING);
        memset(signatureApp, 0, sizeof(SignatureApp));
        signatureApp->bgConfig = BgConfig_New(HEAP_ID_DRAWING);
        signatureApp->template = StringTemplate_Default(HEAP_ID_DRAWING);
        signatureApp->loader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, NARC_INDEX_MSGDATA__PL_MSG, 374, HEAP_ID_DRAWING);

        SetAutorepeat(4, 8);
        SignatureApp_SetVRAMBanks();
        SignatureApp_InitBackgrounds(signatureApp->bgConfig);
        StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 16, 1, HEAP_ID_DRAWING);

        SaveData *saveData = (SaveData *)ApplicationManager_Args(appMan);

        signatureApp->savedSignature = TrainerCaseSaveData_GetSignature(SaveData_GetTrainerCaseSaveData(saveData));
        signatureApp->records = SaveData_GetGameRecords((SaveData *)ApplicationManager_Args(appMan));
        signatureApp->options = SaveData_GetOptions((SaveData *)ApplicationManager_Args(appMan));

        SignatureApp_DrawBackgrounds(signatureApp);

        EnableTouchPad();
        InitializeTouchPad(1);
        SetVBlankCallback(ov58_021D9CB4, signatureApp->bgConfig);
        Font_InitManager(FONT_SUBSCREEN, HEAP_ID_DRAWING);

        SignatureApp_InitFields(signatureApp);
        SignatureApp_InitCharPlttTransferBuffers();
        SignatureApp_LoadButtonSpriteResources(signatureApp);
        SignatureApp_InitButtonSprite(signatureApp);
        SignatureApp_InitWindows(signatureApp, appMan);

        Sound_SetSceneAndPlayBGM(SOUND_SCENE_SUB_56, SEQ_NONE, 0);
        GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
        (*state)++;
        break;
    case SIGNATURE_APP_STATE_FRAME_DELAY:
        signatureApp = ApplicationManager_Data(appMan);
        *state = SIGNATURE_APP_STATE_WAIT_FOR_FADE;
        return TRUE;
    }

    return FALSE;
}

BOOL SignatureApp_Main(ApplicationManager *appMan, int *state);

BOOL SignatureApp_Exit(ApplicationManager *appMan, int *state);

void ov58_021D9CB4(void *bgConfig);

void SignatureApp_SetVRAMBanks(void);

void SignatureApp_InitBackgrounds(BgConfig *bgConfig);

void SignatureApp_InitFields(SignatureApp *signatureApp);

void SignatureApp_FreeMenuAndStrings(SignatureApp *signatureApp);

void SignatureApp_TeardownBgs(BgConfig *bgConfig);

void SignatureApp_DrawBackgrounds(SignatureApp *signatureApp);

void SignatureApp_InitCharPlttTransferBuffers(void);

void SignatureApp_LoadButtonSpriteResources(SignatureApp *signatureApp);

static const struct {
    u16 x;
    u16 y;
    u16 animID;
} sDoneButtonSpriteData[1] = {
    { .x = 224, .y = 175, .animID = DONE_BUTTON_ANIM_STATIC }
};

void SignatureApp_InitButtonSprite(SignatureApp *signatureApp);

void *SignatureApp_PrintButtonText(Window *window, String *string, int yOffset, u8 fontID, TextColor color);

void SignatureApp_InitWindows(SignatureApp *signatureApp, ApplicationManager *appMan);

void SignatureApp_RemoveWindows(SignatureApp *signatureApp);

void SignatureApp_Dummy(SignatureApp *unused);

extern const TouchScreenRect sDoneTouchRect[4];

extern const TouchScreenRect sSignatureTouchRect[2];

void SignatureApp_HandleTouchInput(SignatureApp *signatureApp);

void SignatureApp_AnimateButtonsUnused(Sprite **buttonSprites, int pressedButtonIndex);

void SignatureApp_AnimateDoneButton(Sprite **buttonSprite, BOOL isPressed);

int SignatureApp_MainLoop(SignatureApp *signatureApp, int state);

// this doesn't seem to do anything of value since it's only called in places where the signature can't be updated
void SignatureApp_UpdateSignatureData(SignatureApp *signatureApp);

void SignatureApp_OpenYesNoMenu(BgConfig *bgConfig, YesNoTouchMenu *menu);

int SignatureApp_OpenConfirmDoneMenu(SignatureApp *signatureApp, int state);

int SignatureApp_ConfirmDone(SignatureApp *signatureApp, int state);

int SignatureApp_ConfirmReset(SignatureApp *signatureApp, int state);

int SignatureApp_PrintResetPrompt(SignatureApp *signatureApp, int state);

int SignatureApp_OpenConfirmResetMenu(SignatureApp *signatureApp, int state);

// clang-format off
// because this is 4bpp and a width of 4 pixels is specified in DrawLine, the rightmost 2 columns in these entries are ignored
extern const u8 sBrushData[2][8][16];
// clang-format on

void SignatureApp_BlitBitmapRect(Window *window, void *src, int srcX, int srcY, int srcWidth, int srcHeight, int destX, int destY, int destWidth, int destHeight);

void SignatureApp_DrawLine(Window *window, const u8 *src, int endX, int endY, int *startX, int *startY, int index, int prevBufferSize);

void SignatureApp_UpdatePreviousTouchData(SignatureTouchDataBuffer *touchData, PreviousTouchDataBuffer *prevTouchData);

void SignatureApp_DrawSignature(Window *window, SignatureTouchDataBuffer touchData[], PreviousTouchDataBuffer *prevTouchData, BOOL allowWindowUpdate);

void SignatureApp_Dummy2(SignatureApp *unused);

// this causes a palette slot to slowly transition between red and yellow, but nothing actually reads from that slot
void SignatureApp_GlowEffectUnused(u16 *degrees);

void SignatureApp_Dummy3(Window *unused0, int unused1, TextColor unused2, SignatureApp *unused3);

void SignatureApp_CopyTouchData(SignatureApp *signatureApp);

void SignatureApp_PrintMessage(SignatureApp *signatureApp, int bankEntry);

int SignatureApp_IsPrinterDone(int printerID);

void SignatureApp_ConvertSignature4BppTo1Bpp(u8 *signature1BppOut, u8 *signature4Bpp);

void SignatureApp_HandleDrawingSoundEffects(SignatureApp *signatureApp);

void SignatureApp_PlayDrawingSoundEffect(DrawingState *drawingState);
