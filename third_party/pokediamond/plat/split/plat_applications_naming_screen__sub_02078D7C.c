#include "applications/naming_screen.h"

#include <nitro.h>
#include <string.h>

#include "constants/charcode.h"
#include "constants/graphics.h"
#include "constants/heap.h"

#include "pch/global_pch.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "charcode.h"
#include "charcode_util.h"
#include "font.h"
#include "game_options.h"
#include "genders.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "math_util.h"
#include "message.h"
#include "message_util.h"
#include "narc.h"
#include "overlay_manager.h"
#include "pc_boxes.h"
#include "pltt_transfer.h"
#include "pokemon.h"
#include "pokemon_icon.h"
#include "render_oam.h"
#include "render_window.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "species.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_template.h"
#include "sys_task_extensions.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "unk_02012744.h"
#include "unk_0201567C.h"
#include "vram_transfer.h"

#include "res/graphics/naming_screen/namein.naix"
#include "res/text/bank/generic_names.h"
#include "res/text/bank/naming_screen.h"

// if these are modified, NamingScreen_InitializeCharsGraphics
// and calls to NamingScreen_PrintChars need to be adjusted.
#define NMS_NUM_ROWS 6
#define NMS_NUM_COLS 13

enum NamingScreenControlChars {
    NMS_CONTROL_DAKU = 0xD001,
    NMS_CONTROL_HANDAKU,
    NMS_CONTROL_SPACE,
    NMS_CONTROL_SKIP,
    NMS_BUTTON_START = 0xE001,
    NMS_BUTTON_PAGE_UPPER,
    NMS_BUTTON_PAGE_LOWER,
    NMS_BUTTON_PAGE_OTHERS,
    NMS_BUTTON_PAGE_JP_UNUSED,
    NMS_BUTTON_PAGE_JP_UNUSED_2,
    NMS_BUTTON_BACK,
    NMS_BUTTON_OK,
};

enum NamingScreenAppState {
    NMS_APP_STATE_WAIT_FADE_IN = 0,
    NMS_APP_STATE_INITIAL_DELAY,
    NMS_APP_STATE_RUNNING,
    NMS_APP_STATE_WAIT_FADE_OUT,
};

enum NamingScreenState {
    NMS_STATE_PROCESS_INPUTS = 4,
    NMS_STATE_PRINT_BATTLE_MESSAGE,
    NMS_STATE_WAIT_BATTLE_MESSAGE,
    NMS_STATE_START_FADE_OUT,
};

enum ChangeCharsState {
    CC_STATE_LOAD_GRAPHICS = 0,
    CC_STATE_SET_INITIAL_POSITION,
    CC_STATE_SLIDE_IN,
    CC_STATE_FINISH_SLIDING_OUT,
    CC_STATE_NOTHING,
};

enum NamingScreenSprite {
    NMS_SPRITE_UPPER_BUTTON = 0,
    NMS_SPRITE_LOWER_BUTTON,
    NMS_SPRITE_OTHERS_BUTTON,
    NMS_SPRITE_JP_UNUSED_BUTTON,
    NMS_SPRITE_JP_UNUSED_2_BUTTON,
    NMS_SPRITE_BACK_BUTTON,
    NMS_SPRITE_OK_BUTTON,
    // all sprites before this one are treated as children of this one,
    // and their positions will move when the overlay moves
    NMS_SPRITE_OVERLAY,
    NMS_SPRITE_CURSOR,
    NMS_SPRITE_COUNT,
};

#define NMS_SPRITE_BUTTON_START      NMS_SPRITE_BACK_BUTTON
#define NMS_SPRITE_BUTTON_END        NMS_SPRITE_OK_BUTTON
#define NMS_SPRITE_PAGE_BUTTON_START NMS_SPRITE_UPPER_BUTTON
#define NMS_SPRITE_PAGE_BUTTON_END   NMS_SPRITE_OTHERS_BUTTON

enum NamingScreenWindows {
    // there are two keyboards. when transitioning, both
    // are active (one moves in the other moves out).
    // otherwise, only one is active.
    // these must stay beside each other.
    NMS_WINDOW_KEYBOARD_0 = 0,
    NMS_WINDOW_KEYBOARD_1,
    // this window is never used, only created and destroyed
    NMS_WINDOW_DUMMY,
    NMS_WINDOW_ENTERED_TEXT,

    // commenting out that function, and making these never get used, the result is that
    // nothing changes
    NMS_WINDOW_UNK_0,
    NMS_WINDOW_UNK_1,
    NMS_WINDOW_UNK_2,
    NMS_WINDOW_UNK_3,
    NMS_WINDOW_GROUP_TEXT,
    NMS_WINDOW_PROMPT,
    NMS_WINDOW_COUNT,
};

enum NamingScreenDpadMovement {
    NMS_DPAD_MOVEMENT_NONE = 0,
    NMS_DPAD_MOVEMENT_UP,
    NMS_DPAD_MOVEMENT_DOWN,
    NMS_DPAD_MOVEMENT_LEFT,
    NMS_DPAD_MOVEMENT_RIGHT,
    NMS_DPAD_MOVEMENT_COUNT,
};

typedef struct NamingScreenCursor {
    int x;
    int y;
    int prevX;
    int prevY;
    int deltaX;
    BOOL hasCharacterBeenEntered;
    BOOL ignoreInput;
} NamingScreenCursor;

typedef struct NamingScreen {
    enum NamingScreenType type;
    int playerGenderOrMonSpecies;
    int monForm;
    int maxChars;
    int monGender;
    BOOL printedFromBattleGMM;
    Options *options;
    NamingScreenCursor keyboardCursor;
    u16 plttGlowEffectAngle;
    charcode_t keyboardChars[NMS_NUM_ROWS][NMS_NUM_COLS];
    u16 dummy5;
    charcode_t entryBuf[32];
    charcode_t entryBufBak[32];
    u16 textCursorPos;
    charcode_t tmpBuf[3];
    BgConfig *bgConfig;
    BOOL dummy4;
    StringTemplate *strTemplate;
    MessageLoader *namingScreenMsgLoader;
    MessageLoader *genericNamesMsgLoader;
    MessageLoader *battleStringsMsgLoader;
    String *promptString;
    String *unkJapaneseString;
    String *battleMessageString;
    String *groupTextString;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *spriteResourceCollections[4];
    SpriteResource *spriteResources[2][4];
    SpriteResourcesHeader mainSpriteResourceHeader;
    SpriteResourcesHeader subResourceSpriteHeader;
    // I don't know where 14 comes from.
    // only the first 9 elements are used. (NMS_SPRITE_COUNT)
    Sprite *uiSprites[14];
    Sprite *textCursorSprites[12];
    Sprite *entitySprite[2];
    SysTask *spriteFollowTasks[NMS_SPRITE_OVERLAY];
    Window windows[NMS_WINDOW_COUNT];
    int battleMessagePrinter;
    union {
        enum NamingScreenState main;
        enum ChangeCharsState changeChars;
    } state;
    int currentCharsIdx;
    // initially set to 0 (in memset in init)
    // alternates between 0 and 1. (see NamingScreen_AnimateChangeChars)
    enum BgLayer freeCharsBgLayer;
    VecFx32 charsPosition[2];
    int dummy3;
    int dummy0;
    int dummy1;
    int dummy2;
    BOOL spritesToUpdate[NMS_SPRITE_OVERLAY];
    void *charDataAlloc;
    NNSG2dCharacterData *charData;
    void *monIconRawCharData;
    NNSG2dCharacterData *monIconCharData;
    void *monIconRawPlttData;
    NNSG2dPaletteData *plttData;
    u8 pixelBuf[256];
    PaletteAnimator *touchscreenIconBlinker;
    BOOL isTouchInput;
    int delayUpdateCounter;
} NamingScreen;

typedef struct SubspritePosControllerParameters {
    Sprite *parent;
    Sprite *child;
    int dx;
    int i;
} SubspritePosControllerParameters;

typedef struct OverlayWiggleParameters {
    Sprite *overlaySprite;
    int state;
    fx32 overlayXPosition;
    fx32 overlayYPosition;
} OverlayWiggleParameters;

typedef struct NamingScreenTouchHitbox {
    u8 x;
    u8 y;
    u16 sizeParam : 2;
    u8 cursorX : 5;
    u8 cursorY : 5;
} NamingScreenTouchHitbox;

typedef struct NamingScreenSpriteAnim {
    int x;
    int y;
    int anim;
    int priority;
} NamingScreenSpriteAnim;

typedef struct DpadMovement {
    int x;
    int y;
} DpadMovement;

BOOL NamingScreen_Init(ApplicationManager *appMan, int *state);
BOOL NamingScreen_Main(ApplicationManager *appMan, int *state);
BOOL NamingScreen_Exit(ApplicationManager *appMan, int *state);
void NamingScreen_VBlankCallback(void *unused);
void NamingScreen_InitGraphicsBanks(void);
void NamingScreen_InitBgs(BgConfig *bgConfig);
void NamingScreen_FreeBgs(BgConfig *bgConfig, Window *windows);
void NamingScreen_LoadGraphicsFromNarc(NamingScreen *namingScreen, NARC *narc);
void NamingScreen_AnimateChangeChars(
    BgConfig *bgConfig,
    Window *windows,
    enum ChangeCharsState *statePtr,
    int currentCharsIdx,
    enum BgLayer *bgLayerPtr,
    VecFx32 charsPosition[],
    Sprite **param6,
    void *rawCharData);
void NamingScreen_InitCursorsAndChars(NamingScreen *param0, ApplicationManager *appMan);
void NamingScreen_UpdateCharsPriorities(BgConfig *unused0, enum BgLayer oldBgLayer, VecFx32 unused1[]);
void NamingScreen_InitializeCharsPosition(VecFx32 charsPosition[], enum BgLayer freeBgLayer);
void NamingScreen_LoadObjectGfx(NamingScreen *namingScreen, NARC *narc);
void NamingScreen_InitSprites(NamingScreen *namingScreen);
void NamingScreen_TransferChars(void);
void NamingScreen_InitWindows(NamingScreen *namingScreen, ApplicationManager *appMan, NARC *narc);
void NamingScreen_ProcessDirectionInputs(NamingScreen *namingScreen);
void NamingScreen_PaletteGlowEffect(u16 *param0);
void NamingScreen_PrintChars(
    Window *window,
    const charcode_t *charCodes,
    int baseXOffset,
    int yOffset,
    int charSpacing,
    int renderDelay,
    TextColor textColor,
    void *rawCharData);
void NamingScreen_PrintCharOnWindowAndOBJ(
    Window *window,
    const charcode_t *tmpBuf,
    u8 *pixelBuf,
    String *string);
void NamingScreen_LoadKeyboardLayout(charcode_t out[][13], const int index);
void NamingScreen_PrintLastCharOfEntryBuf(
    Window *windows,
    charcode_t *srcChars,
    int srcCharIdx,
    charcode_t *charCodeBuf,
    u8 *pixelBuf,
    String *string);
int NamingScreen_ProcessCharacterInput(NamingScreen *namingScreen, charcode_t charCode, BOOL isButtonInput);
BOOL NamingScreen_JPFlipDiacritic(
    int tableStart,
    int tableEnd,
    int convColNum,
    int mode,
    charcode_t *charBuf,
    int cursorPos);
BOOL NamingScreen_JPFlipAlphaCase(int tableStart, int tableEnd, charcode_t *charBuf, int cursorPos);
void NamingScreen_UpdateTextCursors(Sprite **textCursorSprites, int textCursorPos, int maxChars);
void NamingScreen_CopyParamsFromArgs(NamingScreen *namingScreen, NamingScreenArgs *namingScreenArgs);
void NamingScreen_InitializeCharsGraphics(
    Window *param0,
    u16 param1,
    int param2,
    TextColor param3,
    void *rawCharData);
void NamingScreen_UpdateCursorSpritePosition(
    NamingScreen *namingScreen,
    enum NamingScreenDpadMovement dpadMovement);
void NamingScreen_UpdateSpriteAnimations(int param0[], Sprite **sprites, int unused);
void NamingScreen_SubspritePosControllerTask(SysTask *task, void *paramsPtr);
void NamingScreen_WiggleOverlayTask(SysTask *task, void *paramsPtr);
void NamingScreen_LoadMonIcon(
    NNSG2dCharacterData *monIconCharData,
    NNSG2dPaletteData *plttData,
    enum Species monSpecies,
    int monForm);
void NamingScreen_ToggleEngineLayers(BOOL enable);
void NamingScreen_PrepareBattleMessage(NamingScreen *namingScreen, ApplicationManager *appMan);
void NamingScreen_InitIconSprite(NamingScreen *namingScreen, AffineSpriteListTemplate *template);
void NamingScreen_UseDefaultName(NamingScreen *namingScreen, NamingScreenArgs *args);
void NamingScreen_PrintMessageOnWindowLeftAlign(Window *window, int unused, String *str);
void NamingScreen_PlaceCursorSprite(NamingScreen *namingScreen);
enum NamingScreenAppState NamingScreen_ProcessInputs(
    NamingScreen *namingScreen,
    enum NamingScreenAppState appState);
BOOL NamingScreen_IsRawStringAllSpaces(charcode_t *rawChars);
void *NamingScreen_PrintStringOnWindowAndGetPixelBuffer(
    Window *window,
    String *string,
    u8 fontId,
    TextColor color);
BOOL NamingScreen_ProcessTouchInputs(NamingScreen *namingScreen);

extern const NamingScreenSpriteAnim sSpriteAnimations[9];

extern const charcode_t sHomeRowAll[13];

extern const charcode_t sHomeRowNumpad[13];

extern const charcode_t *sHomeRowLayouts[5];

extern const u16 sHomeRowCursorXCoords[8];

extern const u8 sHomeRowCursorAnimIDs[7];

extern const charcode_t sCharCodesUpper0[14];

extern const charcode_t sCharCodesUpper1[14];

extern const charcode_t sCharCodesUpper2[14];

extern const charcode_t sCharCodesUpper3[14];

extern const charcode_t sCharCodesUpper4[14];

extern const charcode_t sCharCodesLower0[14];

extern const charcode_t sCharCodesLower1[14];

extern const charcode_t sCharCodesLower2[14];

extern const charcode_t sCharCodesLower3[14];

extern const charcode_t sCharCodesLower4[14];

extern const charcode_t sCharCodesOthers0[14];

extern const charcode_t sCharCodesOthers1[14];

extern const charcode_t sCharCodesOthers2[14];

extern const charcode_t sCharCodesOthers3[14];

extern const charcode_t sCharCodesOthers4[14];

extern const charcode_t sCharCodesJpMisc0[14];

extern const charcode_t sCharCodesJpMisc1[14];

extern const charcode_t sCharCodesJpMisc2[14];

extern const charcode_t sCharCodesJpMisc3[14];

extern const charcode_t sCharCodesJpMisc4[14];

extern const charcode_t sCharCodesNumpad0[18];

extern const charcode_t sCharCodesNumpad1[18];

extern const charcode_t sCharCodesNumpad345[18];

extern const charcode_t *sCharCodes[5][5];

extern const charcode_t sJPCharConversionTable[82][3];

extern const charcode_t sDakutenTable[12][2];

extern const charcode_t sHandakutenTable[10][2];

extern const int sUnkGXObjOffsets0[3];

extern const u8 sCharsBgColor[4];

// these need to be globals for some reason.
extern const charcode_t gNamingScreenDummy0[11];

extern const charcode_t gNamingScreenDummy1[15];

extern const charcode_t gNamingScreenDummy2[12];

extern const charcode_t *sDummy3[3];

extern const int sPromptTextIndices[8];

extern const ApplicationManagerTemplate gNamingScreenAppTemplate;

extern NamingScreen *sNamingScreenDummy;

BOOL NamingScreen_Init(ApplicationManager *appMan, int *state);

void NamingScreen_LoadMonIcon(
    NNSG2dCharacterData *monIconCharData,
    NNSG2dPaletteData *plttData,
    enum Species monSpecies,
    int monForm);

BOOL NamingScreen_Main(ApplicationManager *appMan, int *state);

enum NamingScreenAppState NamingScreen_ProcessInputs(
    NamingScreen *namingScreen,
    enum NamingScreenAppState appState);

#define RANDOM_NAME(TYPE) (TYPE##_First + LCRNG_Next() % (TYPE##_Last - TYPE##_First + 1))

void NamingScreen_UseDefaultName(NamingScreen *namingScreen, NamingScreenArgs *args);

#undef RANDOM_NAME

BOOL NamingScreen_IsRawStringAllSpaces(charcode_t *rawChars);

BOOL NamingScreen_Exit(ApplicationManager *appMan, int *unusedState);

NamingScreenArgs *NamingScreenArgs_Init(
    enum HeapID heapID,
    enum NamingScreenType type,
    int playerGenderOrMonSpecies,
    int maxChars,
    Options *options);

void NamingScreenArgs_Free(NamingScreenArgs *args);

void NamingScreen_VBlankCallback(void *unused);

void NamingScreen_CopyParamsFromArgs(NamingScreen *namingScreen, NamingScreenArgs *namingScreenArgs);

void NamingScreen_InitGraphicsBanks(void);

void NamingScreen_InitBgs(BgConfig *bgConfig);

void NamingScreen_ToggleEngineLayers(BOOL enable);

void NamingScreen_InitCursorsAndChars(NamingScreen *namingScreen, ApplicationManager *appMan);

void NamingScreen_PrepareBattleMessage(NamingScreen *namingScreen, ApplicationManager *appMan);

void NamingScreen_FreeBgs(BgConfig *bgConfig, Window *windows);

void NamingScreen_LoadGraphicsFromNarc(NamingScreen *namingScreen, NARC *narc);

void NamingScreen_TransferChars(void);

void NamingScreen_LoadObjectGfx(NamingScreen *namingScreen, NARC *narc);

void NamingScreen_SubspritePosControllerTask(SysTask *task, void *paramsPtr);

void NamingScreen_InitSprites(NamingScreen *namingScreen);

void NamingScreen_InitIconSprite(NamingScreen *namingScreen, AffineSpriteListTemplate *template);

void NamingScreen_WiggleOverlayTask(SysTask *task, void *paramsPtr);

void NamingScreen_AnimateChangeChars(
    BgConfig *bgConfig,
    Window *windows,
    enum ChangeCharsState *statePtr,
    int currentCharsIdx,
    enum BgLayer *bgLayerPtr,
    VecFx32 charsPosition[],
    Sprite **sprites,
    void *rawCharData);

void NamingScreen_PrintMessageOnWindowLeftAlign(Window *window, int unused, String *str);

void NamingScreen_PrintMessageOnWindow(Window *window, int param1, String *str);

void NamingScreen_InitWindows(NamingScreen *namingScreen, ApplicationManager *appMan, NARC *narc);

void NamingScreen_UpdateCharsPriorities(BgConfig *unused0, enum BgLayer oldBgLayer, VecFx32 unused1[]);

void NamingScreen_InitializeCharsPosition(VecFx32 charsPosition[], enum BgLayer freeBgLayer);

extern const DpadMovement sDpadMovementCoordDeltas[NMS_DPAD_MOVEMENT_COUNT];

int NamingScreen_WrapAroundWithinInterval(int value, int lower, int upper);

void NamingScreen_MoveCursor(NamingScreen *namingScreen, enum NamingScreenDpadMovement dpadMovement);

void NamingScreen_ProcessDirectionInputs(NamingScreen *namingScreen);

void NamingScreen_UpdateCursorSpritePosition(
    NamingScreen *namingScreen,
    enum NamingScreenDpadMovement dpadMovement)
{
    if (namingScreen->keyboardCursor.y != 0) {
        if (namingScreen->keyboardCursor.prevY == 0
            && namingScreen->keyboardCursor.prevY != namingScreen->keyboardCursor.y) {
            Sprite_SetAnim(namingScreen->uiSprites[NMS_SPRITE_CURSOR], 39);
        }

        VecFx32 vec;
        vec.x = FX32_ONE * (26 + namingScreen->keyboardCursor.x * 16);
        vec.y = FX32_ONE * ((111 - 20) + (namingScreen->keyboardCursor.y - 1) * 19);
        Sprite_SetPosition(namingScreen->uiSprites[NMS_SPRITE_CURSOR], &vec);
    } else {
        int buttonID = namingScreen->keyboardChars[namingScreen->keyboardCursor.y][namingScreen->keyboardCursor.x]
            - NMS_BUTTON_PAGE_UPPER;
        VecFx32 vec;

        vec.x = FX32_ONE * sHomeRowCursorXCoords[buttonID];
        vec.y = FX32_CONST(68);

        Sprite_SetAnim(namingScreen->uiSprites[NMS_SPRITE_CURSOR], sHomeRowCursorAnimIDs[buttonID]);
        Sprite_SetPosition(namingScreen->uiSprites[NMS_SPRITE_CURSOR], &vec);
    }

    namingScreen->plttGlowEffectAngle = 180;

    Sprite_SetAnimFrame(namingScreen->uiSprites[NMS_SPRITE_CURSOR], 0);

    namingScreen->keyboardCursor.prevX = namingScreen->keyboardCursor.x;
    namingScreen->keyboardCursor.prevY = namingScreen->keyboardCursor.y;

    if (sDpadMovementCoordDeltas[dpadMovement].x != NMS_DPAD_MOVEMENT_NONE) {
        namingScreen->keyboardCursor.deltaX = sDpadMovementCoordDeltas[dpadMovement].x;
    }
}

void NamingScreen_PaletteGlowEffect(u16 *pSinArg)
{
    *pSinArg += 20;

    if (*pSinArg > 360) {
        *pSinArg = 0;
    }

    int val = ((CalcSineDegrees_Wraparound(*pSinArg) * 10) / FX32_ONE) + 15;
    GXRgb rgb = GX_RGB(29, val, 0);

    GX_LoadOBJPltt(&rgb, (16 + 13) * 2, 2);
}

void NamingScreen_PrintChars(
    Window *window,
    const charcode_t *charCodes,
    int baseXOffset,
    int yOffset,
    int charSpacing,
    int renderDelay,
    TextColor textColor,
    void *rawCharData)
{
    int i = 0, charWidth, charXOffset;
    u16 charBuffer[2];
    String *string = String_Init(2, HEAP_ID_NAMING_SCREEN_APP);

    while (charCodes[i] != CHAR_EOS) {
        if (charCodes[i] == NMS_CONTROL_DAKU
            || charCodes[i] == NMS_CONTROL_HANDAKU
            || charCodes[i] == NMS_CONTROL_SPACE) {
            u16 v5 = charCodes[i] - NMS_CONTROL_DAKU;
            Window_BlitBitmapRect(
                window,
                (void *)&rawCharData[v5 * 8 * 8 * 4 / 2],
                0,
                0,
                12,
                12,
                baseXOffset + i * charSpacing,
                yOffset + 2,
                12,
                12);
        } else {
            if (charCodes[i] == NMS_CONTROL_SKIP) {
                i++;
                continue;
            }

            charBuffer[0] = charCodes[i];
            charBuffer[1] = CHAR_EOS;

            charWidth = Font_CalcCharArrayWidth(FONT_SYSTEM, charBuffer, 0);
            charXOffset = baseXOffset + i * charSpacing + ((charSpacing - charWidth) / 2);

            String_CopyChars(string, charBuffer);
            Text_AddPrinterWithParamsAndColor(
                window,
                FONT_SYSTEM,
                string,
                charXOffset,
                yOffset,
                renderDelay,
                textColor,
                NULL);
        }

        i++;
    }

    String_Free(string);
}

extern const u8 sUnkGXObjOffsets1[4];

void *NamingScreen_PrintStringOnWindowAndGetPixelBuffer(
    Window *window,
    String *string,
    u8 fontId,
    const TextColor color)
{
    Text_AddPrinterWithParamsAndColor(window, fontId, string, 0, 0, TEXT_SPEED_NO_TRANSFER, color, NULL);
    return window->pixels;
}

void NamingScreen_PrintCharOnWindowAndOBJ(
    Window *windows,
    const charcode_t *tmpBuf,
    u8 *pixelBuf,
    String *string)
{
    charcode_t curCharBuf[20 + 1];
    u16 i;
    void *ptr;
    String *string2;

    Window_FillTilemap(&windows[3], 0);
    ptr = NamingScreen_PrintStringOnWindowAndGetPixelBuffer(&windows[3], string, FONT_SUBSCREEN, TEXT_COLOR(13, 14, 15));
    DC_FlushRange(ptr, 0x20 * 4 * 16);

    for (i = 0; i < 4; i++) {
        sub_02012C60(&windows[3], 4, 2, 4 * i, 0, (char *)pixelBuf);
        DC_FlushRange(pixelBuf, 0x20 * 4 * 2);
        GXS_LoadOBJ(pixelBuf, sUnkGXObjOffsets1[i] * 0x20, 0x20 * 4 * 2);
    }

    string2 = String_Init(20 + 1, HEAP_ID_NAMING_SCREEN_APP);

    for (i = 0; i < 3; i++) {
        curCharBuf[0] = tmpBuf[i];
        curCharBuf[1] = CHAR_EOS;

        Window_FillTilemap(&windows[i], 0);
        String_CopyChars(string2, curCharBuf);

        ptr = NamingScreen_PrintStringOnWindowAndGetPixelBuffer(
            &windows[i],
            string2,
            FONT_SUBSCREEN,
            TEXT_COLOR(13, 14, 15));

        DC_FlushRange(ptr, 0x20 * 4);
        GXS_LoadOBJ(ptr, sUnkGXObjOffsets0[i] * 0x20, 0x20 * 4);
    }

    String_Free(string2);
}

void NamingScreen_PrintLastCharOfEntryBuf(
    Window *windows,
    charcode_t *srcChars,
    int srcCharIdx,
    charcode_t *charCodeBuf,
    u8 *pixelBuf,
    String *string)
{
    int i, j;
    const u16 *dummy = NULL;
    u16 charCode;

    if (srcCharIdx == CHAR_NONE) {
        charCode = NMS_CONTROL_SPACE;
    } else {
        charCode = srcChars[srcCharIdx - 1];
    }

    switch (charCode) {
    case NMS_CONTROL_DAKU:
    case NMS_CONTROL_HANDAKU:
    case NMS_CONTROL_SPACE:
    case NMS_CONTROL_SKIP:
    case NMS_BUTTON_PAGE_UPPER:
    case NMS_BUTTON_PAGE_LOWER:
    case NMS_BUTTON_PAGE_OTHERS:
    case NMS_BUTTON_PAGE_JP_UNUSED:
    case NMS_BUTTON_PAGE_JP_UNUSED_2:
    case NMS_BUTTON_BACK:
    case NMS_BUTTON_OK:
        charCode = CHAR_WIDE_SPACE;
        break;
    }

    for (i = 0; i < 3; i++) {
        charCodeBuf[i] = CHAR_WIDE_SPACE;
    }

    charCodeBuf[0] = charCode;

    if (charCode != CHAR_WIDE_SPACE) {
        for (i = 0; i < NELEMS(sJPCharConversionTable); i++) {
            if (sJPCharConversionTable[i][0] == charCode) {
                for (j = 0; j < 3; j++) {
                    charCodeBuf[j] = sJPCharConversionTable[i][j];
                }
                break;
            }

            if (sJPCharConversionTable[i][2] == charCode) {
                for (j = 0; j < 3; j++) {
                    charCodeBuf[j] = sJPCharConversionTable[i][j];
                }
                break;
            }
        }
    }

    NamingScreen_PrintCharOnWindowAndOBJ(windows, charCodeBuf, pixelBuf, string);
}

void NamingScreen_LoadKeyboardLayout(charcode_t out[][13], const int index)
{
    int i, j;

    for (i = 0; i < NMS_NUM_COLS; i++) {
        out[0][i] = sHomeRowLayouts[index][i];
    }

    for (j = 0; j < NMS_NUM_ROWS - 1; j++) {
        for (i = 0; i < NMS_NUM_COLS; i++) {
            out[1 + j][i] = sCharCodes[index][j][i];
        }
    }
}

int NamingScreen_ProcessCharacterInput(NamingScreen *namingScreen, charcode_t charCode, BOOL isButtonInput);

charcode_t NamingScreen_SearchJPConvTableForNonSpace(const charcode_t *table, int pos);

BOOL NamingScreen_JPFlipAlphaCase(int tableStart, int tableEnd, charcode_t *charBuf, int cursorPos);

BOOL NamingScreen_JPFlipDiacritic(
    int tableStart,
    int tableEnd,
    int convColNum,
    int mode,
    charcode_t *charBuf,
    int cursorPos);

void NamingScreen_UpdateTextCursors(Sprite **textCursorSprites, int textCursorPos, int maxChars);

extern const u8 sCharsAltBgColor[5];

void NamingScreen_InitializeCharsGraphics(
    Window *window,
    u16 bgColor,
    int currentCharsIdx,
    TextColor textColor,
    void *rawCharData);

void NamingScreen_UpdateSpriteAnimations(BOOL spritesToUpdate[], Sprite **sprites, int unused);

void NamingScreen_PlaceCursorSprite(NamingScreen *namingScreen);

extern const NamingScreenTouchHitbox sTouchHitboxes[71];

BOOL NamingScreen_ProcessTouchInputs(NamingScreen *namingScreen);
