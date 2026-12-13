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

static BOOL NamingScreen_Init(ApplicationManager *appMan, int *state);
static BOOL NamingScreen_Main(ApplicationManager *appMan, int *state);
static BOOL NamingScreen_Exit(ApplicationManager *appMan, int *state);
static void NamingScreen_VBlankCallback(void *unused);
static void NamingScreen_InitGraphicsBanks(void);
static void NamingScreen_InitBgs(BgConfig *bgConfig);
static void NamingScreen_FreeBgs(BgConfig *bgConfig, Window *windows);
static void NamingScreen_LoadGraphicsFromNarc(NamingScreen *namingScreen, NARC *narc);
static void NamingScreen_AnimateChangeChars(
    BgConfig *bgConfig,
    Window *windows,
    enum ChangeCharsState *statePtr,
    int currentCharsIdx,
    enum BgLayer *bgLayerPtr,
    VecFx32 charsPosition[],
    Sprite **param6,
    void *rawCharData);
static void NamingScreen_InitCursorsAndChars(NamingScreen *param0, ApplicationManager *appMan);
static void NamingScreen_UpdateCharsPriorities(BgConfig *unused0, enum BgLayer oldBgLayer, VecFx32 unused1[]);
static void NamingScreen_InitializeCharsPosition(VecFx32 charsPosition[], enum BgLayer freeBgLayer);
static void NamingScreen_LoadObjectGfx(NamingScreen *namingScreen, NARC *narc);
static void NamingScreen_InitSprites(NamingScreen *namingScreen);
static void NamingScreen_TransferChars(void);
static void NamingScreen_InitWindows(NamingScreen *namingScreen, ApplicationManager *appMan, NARC *narc);
static void NamingScreen_ProcessDirectionInputs(NamingScreen *namingScreen);
static void NamingScreen_PaletteGlowEffect(u16 *param0);
void NamingScreen_PrintChars(
    Window *window,
    const charcode_t *charCodes,
    int baseXOffset,
    int yOffset,
    int charSpacing,
    int renderDelay,
    TextColor textColor,
    void *rawCharData);
static void NamingScreen_PrintCharOnWindowAndOBJ(
    Window *window,
    const charcode_t *tmpBuf,
    u8 *pixelBuf,
    String *string);
static void NamingScreen_LoadKeyboardLayout(charcode_t out[][13], const int index);
static void NamingScreen_PrintLastCharOfEntryBuf(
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
static void NamingScreen_CopyParamsFromArgs(NamingScreen *namingScreen, NamingScreenArgs *namingScreenArgs);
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
static void NamingScreen_SubspritePosControllerTask(SysTask *task, void *paramsPtr);
static void NamingScreen_WiggleOverlayTask(SysTask *task, void *paramsPtr);
static void NamingScreen_LoadMonIcon(
    NNSG2dCharacterData *monIconCharData,
    NNSG2dPaletteData *plttData,
    enum Species monSpecies,
    int monForm);
static void NamingScreen_ToggleEngineLayers(BOOL enable);
static void NamingScreen_PrepareBattleMessage(NamingScreen *namingScreen, ApplicationManager *appMan);
static void NamingScreen_InitIconSprite(NamingScreen *namingScreen, AffineSpriteListTemplate *template);
static void NamingScreen_UseDefaultName(NamingScreen *namingScreen, NamingScreenArgs *args);
static void NamingScreen_PrintMessageOnWindowLeftAlign(Window *window, int unused, String *str);
void NamingScreen_PlaceCursorSprite(NamingScreen *namingScreen);
static enum NamingScreenAppState NamingScreen_ProcessInputs(
    NamingScreen *namingScreen,
    enum NamingScreenAppState appState);
static BOOL NamingScreen_IsRawStringAllSpaces(charcode_t *rawChars);
static void *NamingScreen_PrintStringOnWindowAndGetPixelBuffer(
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
    enum NamingScreenDpadMovement dpadMovement);

void NamingScreen_PaletteGlowEffect(u16 *pSinArg);

void NamingScreen_PrintChars(
    Window *window,
    const charcode_t *charCodes,
    int baseXOffset,
    int yOffset,
    int charSpacing,
    int renderDelay,
    TextColor textColor,
    void *rawCharData);

extern const u8 sUnkGXObjOffsets1[4];

void *NamingScreen_PrintStringOnWindowAndGetPixelBuffer(
    Window *window,
    String *string,
    u8 fontId,
    const TextColor color);

void NamingScreen_PrintCharOnWindowAndOBJ(
    Window *windows,
    const charcode_t *tmpBuf,
    u8 *pixelBuf,
    String *string);

void NamingScreen_PrintLastCharOfEntryBuf(
    Window *windows,
    charcode_t *srcChars,
    int srcCharIdx,
    charcode_t *charCodeBuf,
    u8 *pixelBuf,
    String *string);

void NamingScreen_LoadKeyboardLayout(charcode_t out[][13], const int index);

int NamingScreen_ProcessCharacterInput(NamingScreen *namingScreen, charcode_t charCode, BOOL isButtonInput);

charcode_t NamingScreen_SearchJPConvTableForNonSpace(const charcode_t *table, int pos)
{
    do {
        pos = NamingScreen_WrapAroundWithinInterval(++pos, 0, 3);
    } while (table[pos] == CHAR_WIDE_SPACE);

    return table[pos];
}

BOOL NamingScreen_JPFlipAlphaCase(int tableStart, int tableEnd, charcode_t *charBuf, int cursorPos)
{
    int i, j;
    u16 charCode, v3;

    if (cursorPos == 0) {
        return FALSE;
    }

    charCode = charBuf[cursorPos - 1];

    for (i = tableStart; i < tableEnd; i++) {
        for (j = 0; j < 3; j++) {
            if (sJPCharConversionTable[i][j] == charCode && charCode != CHAR_WIDE_SPACE) {
                charBuf[cursorPos - 1] = NamingScreen_SearchJPConvTableForNonSpace(sJPCharConversionTable[i], j);
                return TRUE;
            }
        }
    }

    return FALSE;
}

BOOL NamingScreen_JPFlipDiacritic(
    int tableStart,
    int tableEnd,
    int convColNum,
    int mode,
    charcode_t *charBuf,
    int cursorPos)
{
    int i;
    charcode_t charCode;

    if (cursorPos == 0 || charBuf[cursorPos - 1] == CHAR_WIDE_SPACE) {
        return FALSE;
    }

    charCode = charBuf[cursorPos - 1];

    for (i = tableStart; i < tableEnd; i++) {
        if (sJPCharConversionTable[i][0] == charCode) {
            charBuf[cursorPos - 1] = sJPCharConversionTable[i][convColNum];
            return TRUE;
        }
    }

    for (i = tableStart; i < tableEnd; i++) {
        if (sJPCharConversionTable[i][convColNum] == charCode) {
            charBuf[cursorPos - 1] = sJPCharConversionTable[i][0];
            return TRUE;
        }
    }

    switch (mode) {
    case NMS_CONTROL_DAKU:
        for (i = 0; i < NELEMS(sDakutenTable); i++) {
            if (sDakutenTable[i][0] == charCode) {
                charBuf[cursorPos - 1] = sDakutenTable[i][1];
                return TRUE;
            }
        }
        break;
    case NMS_CONTROL_HANDAKU:
        for (i = 0; i < NELEMS(sHandakutenTable); i++) {
            if (sHandakutenTable[i][0] == charCode) {
                charBuf[cursorPos - 1] = sHandakutenTable[i][1];
                return TRUE;
            }
        }
        break;
    case NMS_BUTTON_PAGE_JP_UNUSED_2:
        if (charCode == CHAR_HIRAGANA_DZU) {
            charBuf[cursorPos - 1] = CHAR_HIRAGANA_SOKUON;
            return TRUE;
        }

        if (charCode == CHAR_KATAKANA_DZU) {
            charBuf[cursorPos - 1] = CHAR_KATAKANA_SOKUON;
            return TRUE;
        }
        break;
    }

    return FALSE;
}

void NamingScreen_UpdateTextCursors(Sprite **textCursorSprites, int textCursorPos, int maxChars)
{
    for (int i = 0; i < maxChars; i++) {
        Sprite_SetAnim(textCursorSprites[i], 43);
    }

    if (textCursorPos != maxChars) {
        Sprite_SetAnim(textCursorSprites[textCursorPos], 44);
    }
}

extern const u8 sCharsAltBgColor[5];

void NamingScreen_InitializeCharsGraphics(
    Window *window,
    u16 bgColor,
    int currentCharsIdx,
    TextColor textColor,
    void *rawCharData)
{
    int i;

    Window_FillTilemap(window, bgColor);

    // fill checkerboard
    for (i = 0; i < 6; i++) {
        Window_FillRectWithColor(window, sCharsAltBgColor[currentCharsIdx], 16 + 32 * i, 0, 16, 19);
        Window_FillRectWithColor(window, sCharsAltBgColor[currentCharsIdx], 16 + 32 * i, 19 * 2, 16, 19);
        Window_FillRectWithColor(window, sCharsAltBgColor[currentCharsIdx], 16 + 32 * i, 19 * 4, 16, 19);
    }
    for (i = 0; i < 7; i++) {
        Window_FillRectWithColor(window, sCharsAltBgColor[currentCharsIdx], 32 * i, 19, 16, 19);
        Window_FillRectWithColor(window, sCharsAltBgColor[currentCharsIdx], 32 * i, 19 * 3, 16, 19);
    }

    for (i = 0; i < 5; i++) {
        NamingScreen_PrintChars(
            window,
            sCharCodes[currentCharsIdx][i],
            0,
            i * 19 + 4,
            16,
            TEXT_SPEED_NO_TRANSFER,
            textColor,
            rawCharData);
    }

    Window_CopyToVRAM(window);
}

void NamingScreen_UpdateSpriteAnimations(BOOL spritesToUpdate[], Sprite **sprites, int unused)
{
    int i, j;

    for (i = NMS_SPRITE_PAGE_BUTTON_START; i < NMS_SPRITE_PAGE_BUTTON_END + 1; i++) {
        if (spritesToUpdate[i]) {
            for (j = NMS_SPRITE_PAGE_BUTTON_START; j < NMS_SPRITE_PAGE_BUTTON_END + 1; j++) {
                Sprite_SetAnim(sprites[j], sSpriteAnimations[j].anim);
            }

            Sprite_SetAnim(sprites[i], sSpriteAnimations[i].anim - 3);
            break;
        }
    }

    for (i = NMS_SPRITE_BUTTON_START; i < NMS_SPRITE_BUTTON_END + 1; i++) {
        if (spritesToUpdate[i]) {
            Sprite_SetAnim(sprites[i], sSpriteAnimations[i].anim + 1);
        }
    }

    for (i = 0; i < NMS_SPRITE_OVERLAY; i++) {
        spritesToUpdate[i] = FALSE;
    }
}

void NamingScreen_PlaceCursorSprite(NamingScreen *namingScreen)
{
    if (Sprite_IsAnimated(namingScreen->uiSprites[NMS_SPRITE_CURSOR])) {
        return;
    }
    if (namingScreen->textCursorPos == namingScreen->maxChars) {
        namingScreen->keyboardCursor.x = 12;
        namingScreen->keyboardCursor.y = 0;
        Sprite_SetAnim(namingScreen->uiSprites[NMS_SPRITE_CURSOR], 39);
    } else {
        Sprite_SetAnim(namingScreen->uiSprites[NMS_SPRITE_CURSOR], 39);
    }

    if (!namingScreen->keyboardCursor.hasCharacterBeenEntered) {
        Sprite_SetDrawFlag(namingScreen->uiSprites[NMS_SPRITE_CURSOR], FALSE);
    } else {
        NamingScreen_UpdateCursorSpritePosition(namingScreen, 0);
    }

    namingScreen->keyboardCursor.ignoreInput = FALSE;

    Sprite_SetExplicitOAMMode(namingScreen->uiSprites[NMS_SPRITE_CURSOR], GX_OAM_MODE_NORMAL);
}

extern const NamingScreenTouchHitbox sTouchHitboxes[71];

BOOL NamingScreen_ProcessTouchInputs(NamingScreen *namingScreen)
{
    int i, start = 0;
    u8 x, y, x0, y0, dx, dy;

    if (namingScreen->type == NAMING_SCREEN_TYPE_UNK4) {
        start = 4;
    }

    if (gSystem.touchPressed) {
        x = gSystem.touchX;
        y = gSystem.touchY;

        for (i = start; i < (NELEMS(sTouchHitboxes)); i++) {
            x0 = sTouchHitboxes[i].x;
            y0 = sTouchHitboxes[i].y;

            switch (sTouchHitboxes[i].sizeParam) {
            case 0:
                dx = 32 - 1;
                dy = 22;
                break;
            case 1:
                dx = 32;
                dy = 22;
                break;
            case 2:
                dx = 16;
                dy = 19;
                break;
            }

            if (x >= x0 && y >= y0 && x <= x0 + dx && y <= y0 + dy) {
                namingScreen->keyboardCursor.x = sTouchHitboxes[i].cursorX;
                namingScreen->keyboardCursor.y = sTouchHitboxes[i].cursorY;
                return TRUE;
            }
        }
    }

    return FALSE;
}
