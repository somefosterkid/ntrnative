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

void SignatureApp_VBlankCallback(void *bgConfig);
void SignatureApp_SetVRAMBanks(void);
void SignatureApp_InitBackgrounds(BgConfig *bgConfig);
void SignatureApp_InitFields(SignatureApp *signatureApp);
void SignatureApp_FreeMenuAndStrings(SignatureApp *signatureApp);
void SignatureApp_TeardownBgs(BgConfig *bgConfig);
void SignatureApp_DrawBackgrounds(SignatureApp *signatureApp, NARC *narc);
void SignatureApp_InitCharPlttTransferBuffers(void);
void SignatureApp_LoadButtonSpriteResources(SignatureApp *signatureApp, NARC *narc);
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

int SignatureApp_ConfirmReset(SignatureApp *signatureApp, int state)
{
    int input = YesNoTouchMenu_ProcessInput(signatureApp->yesNoMenu);

    switch (input) {
    case YES_NO_TOUCH_MENU_YES:
        signatureApp->subState = SIGNATURE_APP_SUBSTATE_MAIN;
        Window_EraseMessageBox(&signatureApp->messageWindow, TRUE);
        YesNoTouchMenu_Reset(signatureApp->yesNoMenu);
        Window_FillTilemap(&signatureApp->signatureWindow, 2);
        Window_CopyToVRAM(&signatureApp->signatureWindow);
        break;
    case YES_NO_TOUCH_MENU_NO:
        signatureApp->subState = SIGNATURE_APP_SUBSTATE_MAIN;
        Window_EraseMessageBox(&signatureApp->messageWindow, TRUE);
        YesNoTouchMenu_Reset(signatureApp->yesNoMenu);
        break;
    }

    return state;
}

int SignatureApp_PrintResetPrompt(SignatureApp *signatureApp, int state)
{
    SignatureApp_PrintMessage(signatureApp, Drawing_Text_RedoAutographPrompt);
    signatureApp->subState = SIGNATURE_APP_SUBSTATE_OPEN_RESET_MENU;
    SignatureApp_UpdateSignatureData(signatureApp);

    return state;
}

int SignatureApp_OpenConfirmResetMenu(SignatureApp *signatureApp, int state)
{
    if (SignatureApp_IsPrinterDone(signatureApp->printerID)) {
        signatureApp->subState = SIGNATURE_APP_SUBSTATE_CONFIRM_RESET;
        SignatureApp_OpenYesNoMenu(signatureApp->bgConfig, signatureApp->yesNoMenu);
    }

    SignatureApp_UpdateSignatureData(signatureApp);
    return state;
}

// clang-format off
// because this is 4bpp and a width of 4 pixels is specified in DrawLine, the rightmost 2 columns in these entries are ignored
extern const u8 sBrushData[2][8][16];
// clang-format on

void SignatureApp_BlitBitmapRect(Window *window, void *src, int srcX, int srcY, int srcWidth, int srcHeight, int destX, int destY, int destWidth, int destHeight)
{
    if (destX < 0) {
        int delta = -destX;

        if (delta > destWidth) {
            delta = destWidth;
        }

        destX = 0;
        srcX += delta;
        srcWidth -= delta;
        destWidth -= delta;
    }

    if (destY < 0) {
        int delta = -destY;

        if (delta > destHeight) {
            delta = destHeight;
        }

        destY = 0;
        srcY += delta;
        srcHeight -= delta;
        destHeight -= delta;
    }

    Window_BlitBitmapRect(window, src, srcX, srcY, srcWidth, srcHeight, destX, destY, destWidth, destHeight);
}

void SignatureApp_DrawLine(Window *window, const u8 *src, int endX, int endY, int *startX, int *startY, int index, int prevBufferSize)
{
    int destX = *startX;
    int destY = *startY;
    int maxX = endX;
    int maxY = endY;

    if (index == 0 && prevBufferSize == 0) {
        *startX = endX;
        *startY = endY;
        return;
    }

    int xDistance = MATH_IAbs(maxX - destX);
    int yDistance = MATH_IAbs(maxY - destY);

    int tmp;

    if (xDistance > yDistance) {
        int deltaY;
        if (destX > maxX) {
            deltaY = destY > maxY ? 1 : -1;
            tmp = destX;
            destX = maxX;
            maxX = tmp;
            destY = maxY;
        } else {
            deltaY = destY < maxY ? 1 : -1;
        }

        SignatureApp_BlitBitmapRect(window, (void *)src, 0, 0, 4, 4, destX, destY, 4, 4);
        int distanceUntilYChange = xDistance >> 1;

        while (++destX <= maxX) {
            if ((distanceUntilYChange -= yDistance) < 0) {
                distanceUntilYChange += xDistance;
                destY += deltaY;
            }

            SignatureApp_BlitBitmapRect(window, (void *)src, 0, 0, 4, 4, destX, destY, 4, 4);
        }
    } else {
        int deltaX;
        if (destY > maxY) {
            deltaX = destX > maxX ? 1 : -1;
            tmp = destY;
            destY = maxY;
            maxY = tmp;
            destX = maxX;
        } else {
            deltaX = destX < maxX ? 1 : -1;
        }

        SignatureApp_BlitBitmapRect(window, (void *)src, 0, 0, 4, 4, destX, destY, 4, 4);
        int distanceUntilXChange = yDistance >> 1;

        while (++destY <= maxY) {
            if ((distanceUntilXChange -= xDistance) < 0) {
                distanceUntilXChange += yDistance;
                destX += deltaX;
            }

            SignatureApp_BlitBitmapRect(window, (void *)src, 0, 0, 4, 4, destX, destY, 4, 4);
        }
    }

    *startX = endX;
    *startY = endY;
}

void SignatureApp_UpdatePreviousTouchData(SignatureTouchDataBuffer *touchData, PreviousTouchDataBuffer *prevTouchData)
{
    for (int i = 0; i < DUMMY_COUNT; i++) {
        prevTouchData[i].bufferSize = touchData[i].bufferSize;

        if (touchData[i].bufferSize != 0) {
            prevTouchData[i].lastX = touchData[i].x[touchData[i].bufferSize - 1];
            prevTouchData[i].lastY = touchData[i].y[touchData[i].bufferSize - 1];
        }
    }
}

void SignatureApp_DrawSignature(Window *window, SignatureTouchDataBuffer touchData[], PreviousTouchDataBuffer *prevTouchData, BOOL allowWindowUpdate)
{
    int i;
    BOOL windowUpdate = FALSE;

    for (i = 0; i < DUMMY_COUNT; i++) {
        if (touchData[i].bufferSize != 0) {
            int prevX, prevY;
            if (prevTouchData[i].bufferSize) {
                prevX = prevTouchData[i].lastX - SIGNATURE_WINDOW_START_TILE_X * TILE_WIDTH_PIXELS;
                prevY = prevTouchData[i].lastY - SIGNATURE_WINDOW_START_TILE_Y * TILE_HEIGHT_PIXELS;
            }

            for (int j = 0; j < touchData[i].bufferSize; j++) {
                int x = touchData[i].x[j] - SIGNATURE_WINDOW_START_TILE_X * TILE_WIDTH_PIXELS;
                int y = touchData[i].y[j] - SIGNATURE_WINDOW_START_TILE_Y * TILE_HEIGHT_PIXELS;

                SignatureApp_DrawLine(window, sBrushData[0][touchData[i].brushTypeUnused], x, y, &prevX, &prevY, j, prevTouchData[i].bufferSize);

                windowUpdate = TRUE;
            }
        }
    }

    if (windowUpdate && allowWindowUpdate) {
        Window_CopyToVRAM(window);
    }

    SignatureApp_UpdatePreviousTouchData(touchData, prevTouchData);

    for (i = 0; i < DUMMY_COUNT; i++) {
        touchData[i].bufferSize = 0;
    }
}

void SignatureApp_Dummy2(SignatureApp *unused)
{
    return;
}

// this causes a palette slot to slowly transition between red and yellow, but nothing actually reads from that slot
void SignatureApp_GlowEffectUnused(u16 *degrees)
{
    *degrees += 20;

    if (*degrees > 360) {
        *degrees = 0;
    }

    int greenValue = CalcSineDegrees_Wraparound(*degrees) * 10 / FX32_ONE + 15;
    GXRgb rgb = GX_RGB(29, greenValue, 0);

    GX_LoadOBJPltt(&rgb, 12 * sizeof(u16), sizeof(GXRgb));
}

void SignatureApp_Dummy3(Window *unused0, int unused1, TextColor unused2, SignatureApp *unused3)
{
    return;
}

void SignatureApp_CopyTouchData(SignatureApp *signatureApp)
{
    signatureApp->touchDataBuffers[0] = signatureApp->touchDataBuffer;
}

void SignatureApp_PrintMessage(SignatureApp *signatureApp, int bankEntry)
{
    String *fmtString = String_Init(40 * 2, HEAP_ID_DRAWING);

    MessageLoader_GetString(signatureApp->loader, bankEntry, fmtString);
    StringTemplate_Format(signatureApp->template, signatureApp->messageText, fmtString);
    String_Free(fmtString);
    Window_FillTilemap(&signatureApp->messageWindow, 15);
    Window_DrawMessageBoxWithScrollCursor(&signatureApp->messageWindow, FALSE, 1, 10);

    signatureApp->printerID = Text_AddPrinterWithParams(&signatureApp->messageWindow, FONT_MESSAGE, signatureApp->messageText, 0, 0, Options_TextFrameDelay(signatureApp->options), NULL);
}

int SignatureApp_IsPrinterDone(int printerID)
{
    return !Text_IsPrinterActive(printerID);
}

void SignatureApp_ConvertSignature4BppTo1Bpp(u8 *signature1BppOut, u8 *signature4Bpp)
{
    int bytesWritten = 0;
    int bitIndex = 0;
    *signature1BppOut = 0;

    for (int i = 0; i < SIGNATURE_WIDTH * SIGNATURE_HEIGHT * TILE_SIZE_4BPP; i++) {
        int pixel = signature4Bpp[i] & 0xF;

        if (pixel == 1) {
            *signature1BppOut |= (1 << bitIndex);
        }

        bitIndex++;
        pixel = signature4Bpp[i] >> 4;

        if (pixel == 1) {
            *signature1BppOut |= (1 << bitIndex);
        }

        bitIndex++;

        if (bitIndex == 8) {
            bytesWritten++;
            signature1BppOut++;
            *signature1BppOut = 0;
            bitIndex = 0;
        }

        // should be checking for SIGNATURE_WIDTH * SIGNATURE_HEIGHT * TILE_SIZE_1BPP here, but this check doesn't do anything either way
        if (bytesWritten >= SIGNATURE_WIDTH * SIGNATURE_HEIGHT * TILE_SIZE_4BPP) {
            GF_ASSERT(FALSE);
        }
    }
}

void SignatureApp_HandleDrawingSoundEffects(SignatureApp *signatureApp)
{
    int distance;

    if (gSystem.touchX != (u16)TOUCHSCREEN_INPUT_NONE && gSystem.touchY != (u16)TOUCHSCREEN_INPUT_NONE && signatureApp->lastTouchedX != (u16)TOUCHSCREEN_INPUT_NONE && signatureApp->lastTouchedY != (u16)TOUCHSCREEN_INPUT_NONE) {
        if (signatureApp->lastTouchedX > gSystem.touchX) {
            distance = signatureApp->lastTouchedX - gSystem.touchX;
            signatureApp->drawingState.currentXDirection = -1;
        } else {
            distance = gSystem.touchX - signatureApp->lastTouchedX;
            signatureApp->drawingState.currentXDirection = 1;
        }

        if (3 <= distance && distance <= 40) {
            if (signatureApp->lastTouchedY > gSystem.touchY) {
                distance = signatureApp->lastTouchedY - gSystem.touchY;
                signatureApp->drawingState.currentYDirection = -1;
            } else {
                distance = gSystem.touchY - signatureApp->lastTouchedY;
                signatureApp->drawingState.currentYDirection = 1;
            }

            if (distance <= 40) {
                SignatureApp_PlayDrawingSoundEffect(&signatureApp->drawingState);
            }
        } else if (distance <= 40) {
            if (signatureApp->lastTouchedY > gSystem.touchY) {
                distance = signatureApp->lastTouchedY - gSystem.touchY;
                signatureApp->drawingState.currentYDirection = -1;
            } else {
                distance = gSystem.touchY - signatureApp->lastTouchedY;
                signatureApp->drawingState.currentYDirection = 1;
            }

            if (3 <= distance && distance <= 40) {
                SignatureApp_PlayDrawingSoundEffect(&signatureApp->drawingState);
            }
        }
    }

    signatureApp->lastTouchedX = gSystem.touchX;
    signatureApp->lastTouchedY = gSystem.touchY;
}

void SignatureApp_PlayDrawingSoundEffect(DrawingState *drawingState)
{
    if (drawingState->previousXDirection == 0 && drawingState->previousYDirection == 0) {
        if (!Sound_IsEffectPlaying(SEQ_SE_DP_KYU01_sseq)) {
            Sound_PlayEffect(SEQ_SE_DP_KYU01_sseq);
        }
    }

    if (drawingState->previousXDirection * drawingState->currentXDirection < 0 || drawingState->previousYDirection * drawingState->currentYDirection < 0) {
        if (!Sound_IsEffectPlaying(SEQ_SE_DP_KYU01_sseq)) {
            Sound_PlayEffect(SEQ_SE_DP_KYU01_sseq);
        }
    }

    drawingState->previousXDirection = drawingState->currentXDirection;
    drawingState->previousYDirection = drawingState->currentYDirection;
    drawingState->currentXDirection = 0;
    drawingState->currentYDirection = 0;
}
