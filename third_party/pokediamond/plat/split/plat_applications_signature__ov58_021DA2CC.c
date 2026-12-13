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

static void SignatureApp_VBlankCallback(void *bgConfig);
static void SignatureApp_SetVRAMBanks(void);
static void SignatureApp_InitBackgrounds(BgConfig *bgConfig);
static void SignatureApp_InitFields(SignatureApp *signatureApp);
static void SignatureApp_FreeMenuAndStrings(SignatureApp *signatureApp);
static void SignatureApp_TeardownBgs(BgConfig *bgConfig);
void SignatureApp_DrawBackgrounds(SignatureApp *signatureApp, NARC *narc);
void SignatureApp_InitCharPlttTransferBuffers(void);
void SignatureApp_LoadButtonSpriteResources(SignatureApp *signatureApp, NARC *narc);
void SignatureApp_InitButtonSprite(SignatureApp *signatureApp);
void SignatureApp_InitWindows(SignatureApp *signatureApp, ApplicationManager *appMan);
void SignatureApp_RemoveWindows(SignatureApp *signatureApp);
int SignatureApp_MainLoop(SignatureApp *signatureApp, int state);
int SignatureApp_OpenConfirmDoneMenu(SignatureApp *signatureApp, int state);
int SignatureApp_ConfirmDone(SignatureApp *signatureApp, int state);
static int SignatureApp_PrintResetPrompt(SignatureApp *signatureApp, int state);
static int SignatureApp_OpenConfirmResetMenu(SignatureApp *signatureApp, int state);
void SignatureApp_DrawSignature(Window *window, SignatureTouchDataBuffer touchData[], PreviousTouchDataBuffer *prevTouchData, BOOL allowWindowUpdate);
void SignatureApp_Dummy2(SignatureApp *unused);
static void SignatureApp_GlowEffectUnused(u16 *degrees);
void SignatureApp_Dummy3(Window *unused0, int unused1, TextColor unused2, SignatureApp *unused3);
void SignatureApp_CopyTouchData(SignatureApp *signatureApp);
void SignatureApp_PrintMessage(SignatureApp *signatureApp, int bankEntry);
int SignatureApp_IsPrinterDone(int printerID);
void SignatureApp_AnimateButtonsUnused(Sprite **buttonSprites, int pressedButtonIndex);
void SignatureApp_AnimateDoneButton(Sprite **buttonSprite, BOOL isPressed);
static int SignatureApp_ConfirmReset(SignatureApp *signatureApp, int state);
static void SignatureApp_ConvertSignature4BppTo1Bpp(u8 *signature1BppOut, u8 *signature4Bpp);
void SignatureApp_HandleDrawingSoundEffects(SignatureApp *signatureApp);
static void SignatureApp_PlayDrawingSoundEffect(DrawingState *drawingState);

extern int (*sSubStateFuncs[])(SignatureApp *signatureApp, int state);

enum SignatureAppState {
    SIGNATURE_APP_STATE_INIT = 0,
    SIGNATURE_APP_STATE_FRAME_DELAY,
    SIGNATURE_APP_STATE_WAIT_FOR_FADE = 0,
    SIGNATURE_APP_STATE_MAIN,
    SIGNATURE_APP_STATE_EXIT_AFTER_FADE,
};

BOOL SignatureApp_Init(ApplicationManager *appMan, int *state);

BOOL SignatureApp_Main(ApplicationManager *appMan, int *state);

BOOL SignatureApp_Exit(ApplicationManager *appMan, int *state);

void SignatureApp_VBlankCallback(void *bgConfig);

void SignatureApp_SetVRAMBanks(void);

void SignatureApp_InitBackgrounds(BgConfig *bgConfig);

void SignatureApp_InitFields(SignatureApp *signatureApp);

void SignatureApp_FreeMenuAndStrings(SignatureApp *signatureApp);

void SignatureApp_TeardownBgs(BgConfig *bgConfig);

void SignatureApp_DrawBackgrounds(SignatureApp *signatureApp, NARC *narc);

void SignatureApp_InitCharPlttTransferBuffers(void);

void SignatureApp_LoadButtonSpriteResources(SignatureApp *signatureApp, NARC *narc);

extern const struct {
    u16 x;
    u16 y;
    u16 animID;
} sDoneButtonSpriteData[1];

void SignatureApp_InitButtonSprite(SignatureApp *signatureApp);

void *SignatureApp_PrintButtonText(Window *window, String *string, int yOffset, u8 fontID, TextColor color)
{
    int stringWidth = Font_CalcStringWidth(FONT_SUBSCREEN, string, 0);
    int xOffset = (window->width * TILE_WIDTH_PIXELS - stringWidth) / 2;

    Text_AddPrinterWithParamsAndColor(window, fontID, string, xOffset, yOffset, TEXT_SPEED_NO_TRANSFER, color, NULL);

    return window->pixels;
}

void SignatureApp_InitWindows(SignatureApp *signatureApp, ApplicationManager *appMan)
{
    Window_Add(signatureApp->bgConfig, &signatureApp->messageWindow, BG_LAYER_MAIN_0, 2, 1, MESSAGE_WINDOW_TILE_W, MESSAGE_WINDOW_TILE_H, 13, SIGNATURE_BASE_TILE_MESSAGE_WINDOW);
    Window_FillTilemap(&signatureApp->messageWindow, 15);
    Window_Add(signatureApp->bgConfig, &signatureApp->signatureWindow, BG_LAYER_MAIN_1, SIGNATURE_WINDOW_START_TILE_X, SIGNATURE_WINDOW_START_TILE_Y, SIGNATURE_WIDTH, SIGNATURE_HEIGHT, 1, 1);
    Window_FillTilemap(&signatureApp->signatureWindow, 2);
    Window_Add(signatureApp->bgConfig, &signatureApp->buttonWindow, BG_LAYER_MAIN_1, 26, 21, DONE_BUTTON_WIDTH, DONE_BUTTON_HEIGHT, 2, SIGNATURE_BASE_TILE_BUTTON_WINDOW);
    Window_FillTilemap(&signatureApp->buttonWindow, 0);

    void *pixels = SignatureApp_PrintButtonText(&signatureApp->buttonWindow, signatureApp->buttonText, 1, FONT_SUBSCREEN, TEXT_COLOR(14, 7, 2));

    DC_FlushRange(pixels, TILE_SIZE_4BPP * DONE_BUTTON_WIDTH * DONE_BUTTON_HEIGHT);

    for (int i = 0; i < 2; i++) {
        sub_02012C60(&signatureApp->buttonWindow, DONE_BUTTON_WIDTH / 2, DONE_BUTTON_HEIGHT, (DONE_BUTTON_WIDTH / 2) * i, 0, (char *)signatureApp->buttonPixelBuffer);
        DC_FlushRange(signatureApp->buttonPixelBuffer, TILE_SIZE_4BPP * (DONE_BUTTON_WIDTH / 2) * DONE_BUTTON_HEIGHT);
        GX_LoadOBJ(signatureApp->buttonPixelBuffer, i * TILE_SIZE_4BPP * (DONE_BUTTON_WIDTH / 2) * DONE_BUTTON_HEIGHT, TILE_SIZE_4BPP * (DONE_BUTTON_WIDTH / 2) * DONE_BUTTON_HEIGHT);
    }

    Window_Add(signatureApp->bgConfig, &signatureApp->descriptionWindow, BG_LAYER_MAIN_1, 2, 2, 28, 2, 13, SIGNATURE_BASE_TILE_BUTTON_WINDOW + DONE_BUTTON_WIDTH * DONE_BUTTON_HEIGHT);

    int stringWidth = Font_CalcStringWidth(FONT_MESSAGE, signatureApp->descriptionText, 0);
    int xOffset = (28 * TILE_WIDTH_PIXELS - stringWidth) / 2;

    Window_FillTilemap(&signatureApp->descriptionWindow, 0);
    Text_AddPrinterWithParamsAndColor(&signatureApp->descriptionWindow, FONT_MESSAGE, signatureApp->descriptionText, xOffset, 0, TEXT_SPEED_INSTANT, TEXT_COLOR(1, 2, 0), NULL);

    for (int i = 0; i < DUMMY_COUNT; i++) {
        Window_Add(signatureApp->bgConfig, &signatureApp->dummyWindows[i], BG_LAYER_SUB_0, 5, 3 + i * 4, 10, 2, 13, 1 + i * 20);
        Window_FillTilemap(&signatureApp->dummyWindows[i], 0);
    }

    SignatureApp_Dummy3(signatureApp->dummyWindows, 0, TEXT_COLOR(14, 13, 15), signatureApp);
}

void SignatureApp_RemoveWindows(SignatureApp *signatureApp)
{
    for (int i = 0; i < DUMMY_COUNT; i++) {
        Window_Remove(&signatureApp->dummyWindows[i]);
    }

    Window_Remove(&signatureApp->descriptionWindow);
    Window_Remove(&signatureApp->buttonWindow);
    Window_Remove(&signatureApp->signatureWindow);
    Window_Remove(&signatureApp->messageWindow);
}

void SignatureApp_Dummy(SignatureApp *unused)
{
    return;
}

extern const TouchScreenRect sDoneTouchRect[4];

extern const TouchScreenRect sSignatureTouchRect[2];

void SignatureApp_HandleTouchInput(SignatureApp *signatureApp)
{
    int touchedIndex = TouchScreen_CheckRectanglePressed(sDoneTouchRect);

    if (touchedIndex != TOUCHSCREEN_INPUT_NONE) {
        if (touchedIndex == 0) {
            if (signatureApp->subState == SIGNATURE_APP_SUBSTATE_MAIN) {
                SignatureApp_PrintMessage(signatureApp, Drawing_Text_IsThisOK);
                signatureApp->subState = SIGNATURE_APP_SUBSTATE_DONE_PRESSED;
                SignatureApp_AnimateDoneButton(signatureApp->sprite, TRUE);
                Sound_PlayEffect(SEQ_SE_DP_DECIDE_sseq);
            }
        } else {
            // impossible to hit this case
            signatureApp->brushTypeUnused = touchedIndex;
            SignatureApp_AnimateButtonsUnused(signatureApp->sprite, touchedIndex);
        }
    }

    int heldIndex = TouchScreen_CheckRectangleHeld(sSignatureTouchRect);

    if (heldIndex != TOUCHSCREEN_INPUT_NONE) {
        SignatureApp_HandleDrawingSoundEffects(signatureApp);
    }

    TouchPadDataBuffer tpBuffer;

    if (WriteAutoSamplingDataToBuffer(&tpBuffer, TOUCH_PAD_EXTERNAL_BUFFER_WRITE_METHOD_ALL_DATA_WITHOUT_WRAPPING, 1) == AUTO_SAMPLING_OPERATION_RESULT_SUCCESS) {
        for (int i = 0; i < tpBuffer.bufferSize; i++) {
            signatureApp->touchDataBuffer.x[i] = tpBuffer.buffer[i].x;
            signatureApp->touchDataBuffer.y[i] = tpBuffer.buffer[i].y;
        }

        signatureApp->touchDataBuffer.bufferSize = tpBuffer.bufferSize;
        signatureApp->touchDataBuffer.brushTypeUnused = signatureApp->brushTypeUnused;
    }
}

void SignatureApp_AnimateButtonsUnused(Sprite **buttonSprites, int pressedButtonIndex)
{
    for (int i = 0; i < 1; i++) {
        if (i == pressedButtonIndex) {
            Sprite_SetAnim(buttonSprites[i], sDoneButtonSpriteData[i].animID + 1);
        } else {
            Sprite_SetAnim(buttonSprites[i], sDoneButtonSpriteData[i].animID);
        }
    }
}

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
