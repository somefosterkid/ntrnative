#include "naming_screen.h"

#include "global.h"

#include "msgdata/msg/msg_0197.h"
#include "msgdata/msg/msg_0249.h"
#include "msgdata/msg/msg_0254.h"

#include "bg_window.h"
#include "filesystem.h"
#include "font.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "launch_application.h"
#include "math_util.h"
#include "menu_input_state.h"
#include "message_format.h"
#include "msgdata.h"
#include "obj_char_transfer.h"
#include "obj_pltt_transfer.h"
#include "pokemon_icon_idx.h"
#include "screen_fade.h"
#include "sound_02004A44.h"
#include "sprite_transfer.h"
#include "systask_environment.h"
#include "system.h"
#include "text.h"
#include "unk_02005D10.h"
#include "unk_0200B150.h"
#include "unk_02013534.h"
#include "unk_020163E0.h"
#include "vram_transfer_manager.h"

#define NAME_SCREEN_CONTROL_DAKU            0xD001 // unused
#define NAME_SCREEN_CONTROL_HANDAKU         0xD002 // unused
#define NAME_SCREEN_CONTROL_SPACE           0xD003 // unused
#define NAME_SCREEN_CONTROL_SKIP            0xD004 // unused but because it's greyed out
#define NAME_SCREEN_BUTTON_START            0xE001
#define NAME_SCREEN_BUTTON_PAGE_UPPER       0xE002
#define NAME_SCREEN_BUTTON_PAGE_LOWER       0xE003
#define NAME_SCREEN_BUTTON_PAGE_SYMBOLS     0xE004
#define NAME_SCREEN_BUTTON_PAGE_JP_UNUSED   0xE005
#define NAME_SCREEN_BUTTON_PAGE_JP_UNUSED_2 0xE006
#define NAME_SCREEN_BUTTON_BACK             0xE007
#define NAME_SCREEN_BUTTON_OK               0xE008

typedef enum NamingScreenInitState {
    NS_INIT_STATE_LOAD_GFX,
    NS_INIT_STATE_LOAD_MON_ICON,
} NamingScreenInitState;

typedef enum NamingScreenMainState {
    NS_MAIN_STATE_WAIT_FADE_IN,
    NS_MAIN_STATE_FINISH_INIT,
    NS_MAIN_STATE_INPUT_LOOP,
    NS_MAIN_STATE_WAIT_FADE_OUT,
} NamingScreenMainState;

typedef enum NamingScreenPageSwitchState {
    NS_PAGESWITCH_STATE_DRAW_NEW_PAGE,
    NS_PAGESWITCH_STATE_SET_INIT_POS,
    NS_PAGESWITCH_STATE_MOVE_BGS,
    NS_PAGESWITCH_STATE_FINISH_BGS,
    NS_PAGESWITCH_STATE_IDLE,
    NS_PAGESWITCH_STATE_PRINT_BATTLE_MESSAGE,
    NS_PAGESWITCH_STATE_WAIT_BATTLE_MESSAGE,
    NS_PAGESWITCH_STATE_DELAY_AND_FADE_OUT,
} NamingScreenPageSwitchState;

typedef struct NamingScreenCursor {
    int x;
    int y;
    int prevX;
    int prevY;
    int deltaX;
    BOOL showCursor; // always TRUE
    BOOL ignoreInput;
} NamingScreenCursor;

typedef struct NamingScreenAppData {
    NameScreenType type;
    int playerGenderOrMonSpecies;
    int monForm;
    int maxLen;
    int monGender;
    BOOL printedFromBattleGMM; // logic that makes this TRUE is unreachable
    Options *options;
    NamingScreenCursor kbCursor;
    u16 plttGlowEffectAngle;
    u16 keyboard[6][13];
    u8 filler_0D6[2];
    u16 entryBuf[0x20];
    u16 entryBufBak[0x20];
    u16 textCursorPos;
    u16 tmpBuf[3];
    BgConfig *bgConfig;       // 0x160
    BOOL unk_164;             // unused
    MessageFormat *msgFormat; // 0x168
    MsgData *msgData_249;     // 0x16C
    MsgData *msgData_254;     // 0x170
    MsgData *msgData_197;     // 0x174
    String *promptString;
    String *unkJapaneseString;
    String *battleMsgString;
    String *unk_184; // set to a message that was not localized
    SpriteList *spriteList;
    G2dRenderer g2dRender;
    GF_2DGfxResMan *gfxResMen[4];
    SpriteResource *gfxResObjs[2][4];
    SpriteResourcesHeader spriteResHdr_Main;
    SpriteResourcesHeader spriteResHdr_Sub;
    Sprite *uiSprites[14];
    Sprite *textEntrySprites[12];
    Sprite *iconSprites[2];
    SysTask *tasks[7];
    Window windows[10];
    int battleMessageTextPrinterId;
    int pageSwitchState;
    int pageNum;
    GFBgLayer activeKeyboardBgId; // alternates between main 0/1
    VecFx32 bgPosVecs[2];
    int unk_480; // unused
    int unk_484; // set but never used
    int unk_488; // set but never used
    int unk_48C; // set but never used
    BOOL spriteAnimUpdateReq[7];
    void *charDataRaw;
    NNSG2dCharacterData *charData;
    void *monIconCharDaraRaw;
    NNSG2dCharacterData *monIconCharData;
    void *plttDataRaw;
    NNSG2dPaletteData *plttData;
    u8 charBuf[0x100];
    UnkStruct_020163E0 *unk_5C4;
    BOOL isTouchInput;
    int delayCounter;
    MenuInputStateMgr *pMenuInputState;
} NamingScreenAppData; // size: 0x5D4

typedef struct UnkStruct_02102278 {
    u8 x;
    u8 y;
    u16 sizeParam : 2; // GameFreak tried to be size-efficient here, but
    u8 cursorX : 5;    // messed up the data types.
    u8 cursorY : 5;    // cursorX and cursorY should both be u16.
} NamingScreenTouchHitboxDef;

BOOL NamingScreenApp_Init(OverlayManager *ovyMan, int *pState);
static void NamingScreen_LoadMonIcon(NNSG2dCharacterData *pCharData, NNSG2dPaletteData *pPlttData, int species, int form);
BOOL NamingScreenApp_Main(OverlayManager *ovyMan, int *pState);
static NamingScreenMainState NamingScreen_HandleInput(NamingScreenAppData *data, NamingScreenMainState state);
static void NamingScreen_SetDefaultName(NamingScreenAppData *data, NamingScreenArgs *args);
static BOOL NamingScreen_PMCharArrayIsAllSpaces(const u16 *s);
BOOL NamingScreenApp_Exit(OverlayManager *ovyMan, int *pState);
static void NamingScreen_VBlankCB(void *param);
static void NamingScreen_InitFromArgs(NamingScreenAppData *data, NamingScreenArgs *args);
static void NamingScreen_SetGraphicsBanks(void);
static void NamingScreen_SetBgModesAndInitBuffers(BgConfig *bgConfig);
static void NamingScreen_ToggleGfxPlanes(GFPlaneToggle enable);
static void NamingScreen_InitKeyboardAndEntryCursors(NamingScreenAppData *data, OverlayManager *ovyMan);
static void NamingScreen_PrepareBattleMessage(NamingScreenAppData *data, OverlayManager *ovyMan);
static void NamingScreen_UnloadBgGfx(BgConfig *bgConfig, Window *windows);
static void NamingScreen_CreateBgConfigAndLoadGfx(NamingScreenAppData *data, NARC *narc);
static void NamingScreen_InitObjCharPlttTransfer(void);
void NamingScreen_LoadObjGfx(NamingScreenAppData *data, NARC *narc);
void SysTask_NamingScreen_SubspritePosController(SysTask *task, void *taskData);
void NamingScreen_CreateSprites(NamingScreenAppData *data);
void NamingScreen_CreateIconSprite(NamingScreenAppData *data, SpriteTemplate *tmplate);
void SysTask_NamingScreen_WiggleEffect(SysTask *task, void *taskData);
void NamingScreen_HandlePageSwitch(BgConfig *bgConfig, Window *windows, int *pState, int pageNum, GFBgLayer *pBgId, VecFx32 *posVecs, Sprite **pSprites, void *pRawData);
void NamingScreen_PrintMessageOnWindowLeftAlign(Window *window, NameScreenType unused, String *msg);
static void NamingScreen_PrintMessageOnWindowWithMargin(Window *window, NameScreenType unused, String *msg);
static void NamingScreen_InitWindows(NamingScreenAppData *data, OverlayManager *ovyMan, NARC *narc);
static void NamingScreen_SetPageBgPriorities(BgConfig *bgConfig, GFBgLayer bgId, VecFx32 *pos);
static void NamingScreen_SetPagePgPosVecs(VecFx32 *posVecs, GFBgLayer bgId);
static int NamingScreen_WrapAroundWithinInterval(int val, int lo, int hi);
static void NamingScreen_MoveKeyboardCursor(NamingScreenAppData *data, int dpadMovement);
static void NamingScreen_GetPlayerInput(NamingScreenAppData *data);
static void NamingScreen_UpdateCursorSpritePosition(NamingScreenAppData *data, int dpadMovement);
static void NamingScreen_PaletteGlowEffect(u16 *pSinArg);
static void NamingScreen_BlitRawCharactersToWindow(Window *window, const u16 *rawChars, int x, int y, int spacing, int textSpeed, u32 color, u8 *buttonPixels);
static void *NamingScreen_PrintStringOnWindow_GetPixelBuffer(Window *window, String *string, enum Font fontId, u32 color);
static void NamingScreen_PrintCharacterOnWindowAndOBJ(Window *windows, const u16 *tmpBuf, void *charBuf, String *string);
static void NamingScreen_PrintLastCharacterOfEntryBuf(Window *window, u16 *entryBuf, u16 cursorPos, u16 *tmpBuf, void *charBuf, String *string);
static void NamingScreen_LoadKeyboardLayout(u16 (*keyboard)[13], const int pageNum);
static NamingScreenMainState NamingScreen_HandleCharacterInput(NamingScreenAppData *data, u16 key, BOOL isButtonInput);
static void NamingScreen_UpdateFieldMenuInputState(NamingScreenAppData *data, BOOL toggle);
static int NamingScreen_SearchJpConvTableForNonSpace(const u16 *table, int pos);
static BOOL NamingScreen_JP_FlipAlphaCase(int tableStart, int tableEnd, u16 *pmCharBuf, int cursorPos);
static BOOL NamingScreen_JP_FlipDiacritic(int tableStart, int tableEnd, int convColno, int mode, u16 *pmCharBuf, int cursorPos);
static void NamingScreen_UpdateSprite_HighlightedCharacterInInputBuffer(Sprite **sprites, int cursorPos, int maxLen);
static void NamingScreen_DrawKeyboardOnWindow(Window *window, u16 fillVal, int pageNum, u32 textColor, u8 *pRawData);
static void NamingScreen_UpdateSpritesAnims(BOOL *req, Sprite **sprites, int pageNum);
static void NamingScreen_PlaceCursorSprite(NamingScreenAppData *data);
static BOOL NamingScreen_HandleTouchInput(NamingScreenAppData *data);

// set but never referenced, never cleaned up
#if defined(SDK_PORT) || defined(NONMATCHING)
extern NamingScreenAppData *sAppData __asm__("dp_hg_naming_screen_sAppData");
#else
extern NamingScreenAppData *sAppData;
#endif

// sprite params
// [0]: x coord
// [1]: y coord
// [2]: anim
// [3]: priority
extern const int sUISpritesParam[9][4];

extern const u16 sKeyboardHomeRow_All[13];

extern const u16 sKeyboardHomeRow_Numpad[13];

extern const u16 *sKeyboardHomeRowLayoutPtrs[5];

// x coordinates
extern const u16 sHomeRowCursorXCoords[8];

// anim ids
extern const u8 sHomeRowCursorAnimIDs[7];

extern const u16 sKeyboardRow_Upper_1[14];

extern const u16 sKeyboardRow_Upper_2[14];

extern const u16 sKeyboardRow_Upper_3[14];

extern const u16 sKeyboardRow_Upper_4[14];

extern const u16 sKeyboardRow_Upper_5[14];

extern const u16 sKeyboardRow_Lower_1[14];

extern const u16 sKeyboardRow_Lower_2[14];

extern const u16 sKeyboardRow_Lower_3[14];

extern const u16 sKeyboardRow_Lower_4[14];

extern const u16 sKeyboardRow_Lower_5[14];

extern const u16 sKeyboardRow_Symbols_1[14];

extern const u16 sKeyboardRow_Symbols_2[14];

extern const u16 sKeyboardRow_Symbols_3[14];

extern const u16 sKeyboardRow_Symbols_4[14];

extern const u16 sKeyboardRow_Symbols_5[14];

extern const u16 sKeyboardRow_JPMisc_1[14];

extern const u16 sKeyboardRow_JPMisc_2[14];

extern const u16 sKeyboardRow_JPMisc_3[14];

extern const u16 sKeyboardRow_JPMisc_4[14];

extern const u16 sKeyboardRow_JPMisc_5[14];

extern const u16 sKeyboardRow_Numpad_1[18];

extern const u16 sKeyboardRow_Numpad_2[18];

extern const u16 sKeyboardRow_Numpad_345[18];

extern const u16 *sKeyboardLayoutPtrs[5][5];

// These arrays are used to convert Japanese characters in response to pressing R.
extern const u16 sJpCharConvTable[82][3];

#define CHARCONVTBL_ALPHA_BEGIN   0
#define CHARCONVTBL_DAKU_BEGIN    42
#define CHARCONVTBL_HANDAKU_BEGIN 72

extern const u16 sDakutenTable[12][2];

extern const u16 sHandakutenTable[10][2];

// offsets for GXS_LoadOBJ
extern const int sSpriteGfxOffsets[3];

extern const u8 sKeyboardFrameColors[4];

// These were intended for the Japanese build, but their purpose was replaced with GMM.
// The arrays still appear in the final English ROM.
extern const u16 sPrompt_YourName[11];

extern const u16 sPrompt_PokemonsNickname[15];

extern const u16 sPrompt_BoxName[12];

// Required to force the above three arrays to appear in the final ROM.
// This pointer array does not appear in the final ROM.
extern const u16 *sDeadstrippedPointersTable[3];

// These are the GMMs that replace the above.
extern const int _021020B4[8];

extern const OverlayManagerTemplate gOverlayTemplate_NamingScreen;

BOOL NamingScreenApp_Init(OverlayManager *ovyMan, int *pState);

void NamingScreen_LoadMonIcon(NNSG2dCharacterData *pCharData, NNSG2dPaletteData *pPlttData, int species, int form);

BOOL NamingScreenApp_Main(OverlayManager *ovyMan, int *pState);

NamingScreenMainState NamingScreen_HandleInput(NamingScreenAppData *data, NamingScreenMainState state);

#ifdef HEARTGOLD
#define FIRST_DEFAULT_NAME_MALE   msg_0254_00000
#define FIRST_DEFAULT_NAME_FEMALE msg_0254_00018
#define FIRST_DEFAULT_NAME_RIVAL  msg_0254_00084
#else
#define FIRST_DEFAULT_NAME_MALE   msg_0254_00042
#define FIRST_DEFAULT_NAME_FEMALE msg_0254_00060
#define FIRST_DEFAULT_NAME_RIVAL  msg_0254_00085
#endif // HEARTGOLD

// Called when the input is empty
void NamingScreen_SetDefaultName(NamingScreenAppData *data, NamingScreenArgs *args);

BOOL NamingScreen_PMCharArrayIsAllSpaces(const u16 *s);

BOOL NamingScreenApp_Exit(OverlayManager *ovyMan, int *pState);

// -------------------------------
// Public functions
// -------------------------------

NamingScreenArgs *NamingScreen_CreateArgs(enum HeapID heapID, NameScreenType kind, int param, int maxLen, Options *options, MenuInputStateMgr *pMenuInputState);

void NamingScreen_DeleteArgs(NamingScreenArgs *namingScreenArgs);

// -------------------------------
// Back to private scope
// -------------------------------

void NamingScreen_VBlankCB(void *param);

void NamingScreen_InitFromArgs(NamingScreenAppData *data, NamingScreenArgs *args);

void NamingScreen_SetGraphicsBanks(void);

void NamingScreen_SetBgModesAndInitBuffers(BgConfig *bgConfig);

void NamingScreen_ToggleGfxPlanes(GFPlaneToggle enable);

void NamingScreen_InitKeyboardAndEntryCursors(NamingScreenAppData *data, OverlayManager *ovyMan);

void NamingScreen_PrepareBattleMessage(NamingScreenAppData *data, OverlayManager *ovyMan);

void NamingScreen_UnloadBgGfx(BgConfig *bgConfig, Window *windows);

void NamingScreen_CreateBgConfigAndLoadGfx(NamingScreenAppData *data, NARC *narc);

void NamingScreen_InitObjCharPlttTransfer(void);

void NamingScreen_LoadObjGfx(NamingScreenAppData *data, NARC *narc);

typedef struct SubspritePosControllerTaskData {
    Sprite *parent;
    Sprite *child;
    fx32 dx;
    int i;
} SubspritePosControllerTaskData;

void SysTask_NamingScreen_SubspritePosController(SysTask *task, void *taskData);

void NamingScreen_CreateSprites(NamingScreenAppData *data);

void NamingScreen_CreateIconSprite(NamingScreenAppData *data, SpriteTemplate *tmplate) {
    tmplate->position.x = FX32_CONST(24);
    tmplate->position.y = FX32_CONST(8);
    data->iconSprites[0] = Sprite_CreateAffine(tmplate);
    Sprite_SetAnimActiveFlag(data->iconSprites[0], TRUE);

    switch (data->type) {
    case NAME_SCREEN_PLAYER:
        if (data->playerGenderOrMonSpecies == PLAYER_GENDER_MALE) {
            Sprite_SetAnimCtrlSeq(data->iconSprites[0], 48);
        } else {
            Sprite_SetAnimCtrlSeq(data->iconSprites[0], 49);
        }
        break;
    case NAME_SCREEN_RIVAL:
        Sprite_SetAnimCtrlSeq(data->iconSprites[0], 51);
        break;
    case NAME_SCREEN_UNK6:
        Sprite_SetAnimCtrlSeq(data->iconSprites[0], 55);
        break;
    case NAME_SCREEN_GROUP:
        Sprite_SetAnimCtrlSeq(data->iconSprites[0], 54);
        break;
    case NAME_SCREEN_UNK4:
    case NAME_SCREEN_UNK7:
        Sprite_SetAnimCtrlSeq(data->iconSprites[0], 53);
        break;
    case NAME_SCREEN_BOX:
        Sprite_SetAnimCtrlSeq(data->iconSprites[0], 47);
        break;
    case NAME_SCREEN_POKEMON:
        Sprite_SetAnimCtrlSeq(data->iconSprites[0], 50);
        if (data->monGender != 2) {
            tmplate->position.x = (13 * data->maxLen + 80) * FX32_ONE;
            tmplate->position.y = FX32_CONST(27);
            data->iconSprites[1] = Sprite_CreateAffine(tmplate);
            if (data->monGender == 0) {
                Sprite_SetAnimCtrlSeq(data->iconSprites[1], 45);
            } else {
                Sprite_SetAnimCtrlSeq(data->iconSprites[1], 46);
            }
        }
        break;
    }
}

typedef struct WiggleEffectTaskData {
    Sprite *sprite;
    int state;
    fx32 x;
    int y;
} WiggleEffectTaskData;

void SysTask_NamingScreen_WiggleEffect(SysTask *task, void *taskData) {
    WiggleEffectTaskData
        *data
        = taskData;

    VecFx32 matrix;

    matrix.y = data->y;
    matrix.z = 0;
    switch (data->state) {
    case 0:
        matrix.x = data->x + FX32_CONST(4);
        Sprite_SetMatrix(data->sprite, &matrix);
        break;
    case 2:
        matrix.x = data->x - FX32_CONST(3);
        Sprite_SetMatrix(data->sprite, &matrix);
        break;
    case 4:
        matrix.x = data->x + FX32_CONST(2);
        Sprite_SetMatrix(data->sprite, &matrix);
        break;
    case 6:
        matrix.x = data->x;
        Sprite_SetMatrix(data->sprite, &matrix);
        DestroySysTaskAndEnvironment(task); // invalidates data
        break;
    }
    ++data->state; // UB: potential use after free
}

void NamingScreen_HandlePageSwitch(BgConfig *bgConfig, Window *windows, int *pState, int pageNum, GFBgLayer *pBgId, VecFx32 *posVecs, Sprite **pSprites, void *pRawData);

void NamingScreen_PrintMessageOnWindowLeftAlign(Window *window, NameScreenType unused, String *msg);

void NamingScreen_PrintMessageOnWindowWithMargin(Window *window, NameScreenType unused, String *msg);

void NamingScreen_InitWindows(NamingScreenAppData *data, OverlayManager *ovyMan, NARC *narc);

void NamingScreen_SetPageBgPriorities(BgConfig *bgConfig, GFBgLayer bgId, VecFx32 *pos);

void NamingScreen_SetPagePgPosVecs(VecFx32 *posVecs, GFBgLayer bgId);

extern const int sDpadMovementCoordDeltas[5][2];

// If val is outside the range, clamp to the opposite side of that range
// The interval is right half open.
int NamingScreen_WrapAroundWithinInterval(int val, int lo, int hi);

void NamingScreen_MoveKeyboardCursor(NamingScreenAppData *data, int dpadMovement);

void NamingScreen_GetPlayerInput(NamingScreenAppData *data);

void NamingScreen_UpdateCursorSpritePosition(NamingScreenAppData *data, int dpadMovement);

void NamingScreen_PaletteGlowEffect(u16 *pSinArg);

void NamingScreen_BlitRawCharactersToWindow(Window *window, const u16 *rawChars, int x, int y, int spacing, int textSpeed, u32 color, u8 *buttonPixels);

extern const u8 _02101D3C[4];

void *NamingScreen_PrintStringOnWindow_GetPixelBuffer(Window *window, String *string, enum Font fontId, u32 color);

void NamingScreen_PrintCharacterOnWindowAndOBJ(Window *windows, const u16 *tmpBuf, void *charBuf, String *string);

void NamingScreen_PrintLastCharacterOfEntryBuf(Window *window, u16 *entryBuf, u16 cursorPos, u16 *tmpBuf, void *charBuf, String *string);

void NamingScreen_LoadKeyboardLayout(u16 (*keyboard)[13], const int pageNum);

NamingScreenMainState NamingScreen_HandleCharacterInput(NamingScreenAppData *data, u16 key, BOOL isButtonInput);

void NamingScreen_UpdateFieldMenuInputState(NamingScreenAppData *data, BOOL toggle);

int NamingScreen_SearchJpConvTableForNonSpace(const u16 *table, int pos);

BOOL NamingScreen_JP_FlipAlphaCase(int tableStart, int tableEnd, u16 *pmCharBuf, int cursorPos);

BOOL NamingScreen_JP_FlipDiacritic(int tableStart, int tableEnd, int convColno, int mode, u16 *pmCharBuf, int cursorPos);

void NamingScreen_UpdateSprite_HighlightedCharacterInInputBuffer(Sprite **sprites, int cursorPos, int maxLen);

extern const u8 sKeyboardFillValues[5];

void NamingScreen_DrawKeyboardOnWindow(Window *window, u16 fillVal, int pageNum, u32 textColor, u8 *pRawData);

void NamingScreen_UpdateSpritesAnims(BOOL *req, Sprite **sprites, int pageNum);

void NamingScreen_PlaceCursorSprite(NamingScreenAppData *data);

extern const NamingScreenTouchHitboxDef sTouchHitboxDef[71];

BOOL NamingScreen_HandleTouchInput(NamingScreenAppData *data);
