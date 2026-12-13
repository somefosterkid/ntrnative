#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "constants/string.h"
#include "constants/versions.h"
#include "generated/genders.h"

#include "applications/naming_screen.h"
#include "applications/rowan_intro/main.h"

#include "bg_window.h"
#include "brightness_controller.h"
#include "character_sprite.h"
#include "font.h"
#include "game_options.h"
#include "game_start.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "main.h"
#include "message.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon.h"
#include "render_text.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "savedata_misc.h"
#include "screen_fade.h"
#include "sound.h"
#include "sound_playback.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "text_banks.h"
#include "trainer_info.h"
#include "unk_0201567C.h"
#include "yes_no_touch_menu.h"

#include "res/text/bank/rowan_intro.h"

FS_EXTERN_OVERLAY(game_start);

enum RowanIntroState {
    RI_STATE_FIRST_FADE_BLACK_START = 0,
    RI_STATE_FIRST_FADE_BLACK_END,
    RI_STATE_DIALOGUE_WELCOME,
    RI_STATE_FADE_IN_ROWAN_START,
    RI_STATE_FADE_IN_ROWAN_END,
    RI_STATE_DIALOGUE_ROWAN_INTRO,
    RI_STATE_MOVE_ROWAN_RIGHT_FOR_INFO,
    RI_STATE_INFO_CHOICE_BOX,
    RI_STATE_INFO_FADE_BLACK_START,
    RI_STATE_INFO_FADE_BLACK_END,
    RI_STATE_CONTROL_INFO_FADE_IN_START,
    RI_STATE_CONTROL_INFO_FADE_IN_END,
    RI_STATE_CONTROL_INFO_TEXT_0,
    RI_STATE_CONTROL_INFO_SHOW_XY_ICONS,
    RI_STATE_CONTROL_INFO_TEXT_1,
    RI_STATE_CONTROL_INFO_HIDE_XY_ICONS,
    RI_STATE_CONTROL_INFO_TEXT_2,
    RI_STATE_CONTROL_INFO_DIALOGUE_DS_ICON,
    RI_STATE_CONTROL_INFO_TEXT_3,
    RI_STATE_CONTROL_INFO_HIDE_FG,
    RI_STATE_CONTROL_INFO_DIALOGUE_UNDERSTOOD,
    RI_STATE_CONTROL_INFO_SHOW_YESNO,
    RI_STATE_CONTROL_INFO_WAIT_INPUT,
    RI_STATE_CONTROL_INFO_PROCESS_YESNO,
    RI_STATE_CONTROL_INFO_FADE_OUT_START,
    RI_STATE_CONTROL_INFO_FADE_OUT_END,
    RI_STATE_CONTROL_INFO_REPEAT,
    RI_STATE_CONTROL_INFO_DIALOGUE_USE_TOUCHSCREEN,
    RI_STATE_FADE_IN_ROWAN_2_START,
    RI_STATE_FADE_IN_ROWAN_2_END,
    RI_STATE_DIALOGUE_ANOTHER_INFO,
    RI_STATE_ADVENTURE_INFO_FADE_IN_START,
    RI_STATE_ADVENTURE_INFO_FADE_IN_END,
    RI_STATE_ADVENTURE_INFO_TEXT_0,
    RI_STATE_ADVENTURE_INFO_TEXT_1,
    RI_STATE_ADVENTURE_INFO_TEXT_2,
    RI_STATE_ADVENTURE_INFO_TEXT_3,
    RI_STATE_ADVENTURE_INFO_TEXT_4,
    RI_STATE_ADVENTURE_INFO_TEXT_5,
    RI_STATE_ADVENTURE_INFO_FADE_OUT_START,
    RI_STATE_ADVENTURE_INFO_FADE_OUT_END,
    RI_STATE_LEFT_ROWAN_AFTER_INFO,
    RI_STATE_DIALOGUE_WIDELY_INHABITED,
    RI_STATE_PKBL_FADE_START,
    RI_STATE_PKBL_FADE_MIDDLE,
    RI_STATE_PKBL_FADE_END,
    RI_STATE_PKBL_DIALOGUE,
    RI_STATE_PKBL_WAIT_INPUT,
    RI_STATE_PKBL_ANIM_PUSH_IN,
    RI_STATE_PKBL_DIALOGUE_USE_TOUCHSCREEN,
    RI_STATE_PKBL_ANIM_FLASH_0,
    RI_STATE_PKBL_ANIM_FLASH_1,
    RI_STATE_PKBL_ANIM_FLASH_2,
    RI_STATE_PKBL_ANIM_FLASH_3,
    RI_STATE_PKBL_ANIM_SPAWN_PKM_AND_FLASH_4,
    RI_STATE_PKBL_ANIM_MV_PKM_UP_AND_FLASH_END,
    RI_STATE_PKBL_ANIM_MV_PKM_DOWN_AND_BOUNCE,
    RI_STATE_PKBL_ANIM_END_DELAY,
    RI_STATE_PKBL_DIALOGUE_LIVE_ALONGSIDE,
    RI_STATE_PKBL_PUT_AWAY_PKM,
    RI_STATE_BETWEEN_DIALOGUE_DELAY,
    RI_STATE_DIALOGUE_ABOUT_YOURSELF,
    RI_STATE_GENDR_FADE_OUT_ROWAN,
    RI_STATE_GENDR_FADE_IN_AVATAR_PREP,
    RI_STATE_GENDR_FADE_IN_AVATAR_MALE,
    RI_STATE_GENDR_FADE_IN_AVATAR_FEMALE,
    RI_STATE_GENDR_DIALOGUE,
    RI_STATE_GENDR_CHOICE,
    RI_STATE_GENDR_FADE_OUT_AVATAR_FEMALE,
    RI_STATE_GENDR_CENTRE_AVATAR_MALE,
    RI_STATE_GENDR_FADE_OUT_AVATAR_MALE,
    RI_STATE_GENDR_CENTRE_AVATAR_FEMALE,
    RI_STATE_GENDR_CONFIRM_DIALOGUE,
    RI_STATE_GENDR_CONFIRM_CHOICE_BOX,
    RI_STATE_GENDR_REPEAT,
    RI_STATE_NAME_DIALOGUE,
    RI_STATE_NAME_APP_KEYBOARD,
    RI_STATE_NAME_KEYBOARD,
    RI_STATE_NAME_KEYBOARD_FADE_INTO_AVATAR,
    RI_STATE_NAME_CONFIRM_DIALOGUE,
    RI_STATE_NAME_CONFIRM_CHOICE_BOX,
    RI_STATE_NAME_FADE_OUT_AVATAR,
    RI_STATE_LOAD_ROWAN_TILEMAP_0,
    RI_STATE_FADE_IN_ROWAN_AFTER_NAME,
    RI_STATE_DIALOGUE_SO_YOURE,
    RI_STATE_FADE_OUT_ROWAN_FOR_RIVAL,
    RI_STATE_LOAD_RIVAL_TILEMAP,
    RI_STATE_FADE_IN_RIVAL,
    RI_STATE_RIVAL_NAME_DIALOGUE,
    RI_STATE_MOVE_RIVAL_RIGHT_FOR_NAMES,
    RI_STATE_RIVAL_NAME_CHOICE_BOX,
    RI_STATE_MOVE_RIVAL_LEFT_AFTER_NAME,
    RI_STATE_RIVAL_NAME_APP_KEYBOARD,
    RI_STATE_RIVAL_NAME_KEYBOARD,
    RI_STATE_RIVAL_NAME_KEYBOARD_FADE_INTO_AVATAR,
    RI_STATE_RIVAL_NAME_CONFIRM_DIALOGUE,
    RI_STATE_RIVAL_NAME_CONFIRM_CHOICE_BOX,
    RI_STATE_FADE_OUT_RIVAL,
    RI_STATE_LOAD_ROWAN_TILEMAP_1,
    RI_STATE_FADE_IN_ROWAN_AFTER_RIVAL,
    RI_STATE_DELAY_BEFORE_END_0,
    RI_STATE_DIALOGUE_END,
    RI_STATE_FADE_OUT_ROWAN_END,
    RI_STATE_DELAY_BEFORE_END_1,
    RI_STATE_LOAD_MINI_AVATAR,
    RI_STATE_FADE_IN_AVATAR_END,
    RI_STATE_DELAY_BEFORE_END_2,
    RI_STATE_AVATAR_SHRINK_ANIMATION,
    RI_STATE_END,
    RI_STATE_EXIT,
};

enum RowanIntroAppState {
    RI_APP_STATE_INIT = 0,
    RI_APP_STATE_RUNNING,
    RI_APP_STATE_EXIT,
    RI_APP_STATE_CHANGE_APP_WAIT_FADE,
    RI_APP_STATE_CHANGE_APP,
    RI_APP_STATE_INIT_AGAIN,
};

enum MoveBgLayerCases {
    MBL_CASE_CENTRE_AVATAR = 0,
    MBL_CASE_MOVE_RIGHT,
    MBL_CASE_MOVE_LEFT,
};

enum FadeBgLayerState {
    FBL_STATE_INIT = 0,
    FBL_STATE_FADE_IN,
    FBL_STATE_FADE_OUT,
    FBL_STATE_END,
};

enum DisplayMessageState {
    DM_STATE_INIT = 0,
    DM_STATE_PRINT,
    DM_STATE_END,
};

enum BunearyAnimState {
    BA_STATE_INIT = 0,
    BA_STATE_MOVE_UP_BOTTOM_SCREEN,
    BA_STATE_SHOW_ON_TOP_SCREEN,
    BA_STATE_JUMP_UP_AND_DOWN,
    BA_STATE_JUMP_RIGHT,
    BA_STATE_JUMP_LEFT,
    BA_STATE_END,
};

enum ChoicesCase {
    CC_YESNO = 0,
    CC_INFO,
    CC_RIVAL_NAMES,
};

enum DisplayTextBlockCase {
    DTBC_CONTROL_INFO_0 = 0,
    DTBC_ADVENTURE_INFO,
    DTBC_CONTROL_INFO_1,
};

enum DisplayTextBlockState {
    DTB_STATE_INIT = 0,
    DTB_STATE_COPY_WINDOW_TO_VRAM,
    DTB_STATE_FADE_IN_TEXT,
    DTB_STATE_WAIT_FOR_INPUT,
    DTB_STATE_FADE_OUT_TEXT,
    DTB_STATE_EXIT,
};

typedef struct RowanIntro {
    enum HeapID heapID;
    SaveData *saveData;
    Options *options;
    enum RowanIntroState state;
    enum RowanIntroState bufferedState;
    ApplicationManager *appMan;
    BgConfig *bgConfig;
    Window textWindow;
    int choiceBoxState;
    Window choiceBoxWindow;
    ListMenu *listMenu;
    StringList *choices;
    int playerChoice;
    MessageLoader *msgLoader;
    enum DisplayMessageState displayMessageState;
    enum DisplayTextBlockState displayTextBlockState;
    int textPrinterID;
    String *string;
    PaletteAnimator *unk_60;
    StringTemplate *strFormatter;
    YesNoTouchMenu *yesNoTouchMenu;
    SysTask *unused;
    NamingScreenArgs *playerNamingScreenArgs;
    NamingScreenArgs *rivalNamingScreenArgs;
    enum FadeBgLayerState fadeBgLayerState;
    int fadeBgLayerCurAlpha;
    int fadeBgLayerCurAlphaInv;
    enum Gender playerGender;
    // This is an index into the tilemapLocations structure in RowanIntro_LoadLayer3Tilemap
    u8 bgLayer3TilemapIndex;
    // These are indices into the tilemapLocations structure in RowanIntro_LoadTilemap.
    u8 bgLayer1TilemapIndex;
    u8 bgLayer2TilemapIndex;
    // This is an index into the tilemapLocations structure in RowanIntro_LoadSubLayer3Tilemap
    u8 bgSubLayer3TilemapIndex;
    u8 maleRunAnimSpriteIndex;
    u8 maleRunAnimUpdateCounter;
    u8 femaleRunAnimSpriteIndex;
    u8 femaleRunAnimUpdateCounter;
    int delayUpdateCounter;
    union {
        int progressCounter;
        enum BunearyAnimState bunearyAnimState;
    } animData;
    int animDelayUpdateCounter;
    int unused2[3];
    int bunearyAnimCarryover;
    int bunearyParabolaCoeff;
    int bunearyAnimUpdateCounter;
    int bunearyPaletteBlendUpdateCounter;
    u16 *bunearyPalette;
    u16 *bunearyBlendedPalette;
} RowanIntro;

static void RowanIntro_VBlankCallback(void *manager);
static void RowanIntro_InitGraphics(RowanIntro *manager);
static void RowanIntro_FreeGraphics(RowanIntro *manager);
static void RowanIntro_InitMessageStructs(RowanIntro *manager);
static void RowanIntro_FreeMessageStructs(RowanIntro *manager);
// relating to unkown structure
static void RowanIntro_InitYesNoTouchMenu(RowanIntro *manager);
void RowanIntro_FreeYesNoTouchMenu(RowanIntro *manager);
static void RowanIntro_LoadInitialTilemaps(RowanIntro *manager);
static void RowanIntro_LoadLayer3Tilemap(RowanIntro *manager);
static void RowanIntro_LoadTilemap(RowanIntro *manager);
static void RowanIntro_LoadSubLayer3Tilemap(RowanIntro *manager);
static BOOL RowanIntro_Run(RowanIntro *manager);

int RowanIntroTv_Init(ApplicationManager *appMan, int *state);
int RowanIntroTv_Main(ApplicationManager *appMan, int *state);
int RowanIntroTv_Exit(ApplicationManager *appMan, int *state);

extern const ApplicationManagerTemplate sDummyApplicationManagerTemplate;

extern const ApplicationManagerTemplate sTvApplicationTemplate;

BOOL RowanIntro_Init(ApplicationManager *appMan, int *unusedState);

BOOL RowanIntro_Main(ApplicationManager *appMan, int *state);

BOOL RowanIntro_Exit(ApplicationManager *appMan, int *unusedState);

void RowanIntro_VBlankCallback(void *managerVoid);

BOOL RowanIntro_WasPokeballOpened(void);

void RowanIntro_InitGraphics(RowanIntro *manager);

void RowanIntro_FreeGraphics(RowanIntro *manager);

void RowanIntro_InitMessageStructs(RowanIntro *manager);

void RowanIntro_FreeMessageStructs(RowanIntro *manager);

void RowanIntro_InitYesNoTouchMenu(RowanIntro *manager);

void RowanIntro_FreeYesNoTouchMenu(RowanIntro *manager)
{
    YesNoTouchMenu_Free(manager->yesNoTouchMenu);
}

BOOL RowanIntro_FadeBgLayer(
    RowanIntro *manager,
    enum BgLayer bgLayer,
    enum FadeDirection fadeDirection);

BOOL RowanIntro_Delay(RowanIntro *manager, int updateCount);

void RowanIntro_ChangePaletteAndCopyTilemap(RowanIntro *manager, enum BgLayer bgLayer, int palette);

typedef struct ChoiceInfo {
    u32 textID;
    u32 choiceIndex;
} ChoiceInfo;

extern const WindowTemplate sDisplayMessageTemplate;
extern const WindowTemplate sYesNoWindowTemplate;
extern const WindowTemplate sInfoChoiceBoxWindowTemplate;
extern const WindowTemplate sRivalNamesChoiceBoxTemplate;
extern const WindowTemplate sControlInfoTextWindow;
extern const WindowTemplate sAdventureInfoTextWindow;

extern const ListMenuTemplate sChoiceBoxTemplate;

extern const ChoiceInfo sYesNoChoiceInfos[2];

extern const ChoiceInfo sInfoChoiceInfos[3];

extern const ChoiceInfo sRivalNameChoiceInfos[5];

extern const ChoiceInfo sUnusedRivalNameChoiceInfos[5];

BOOL RowanIntro_DisplayMessage(RowanIntro *manager, u32 textID, BOOL endEarly);

void RowanIntro_ListMenuCursorCallback(ListMenu *menu, u32 index, u8 onInit);

BOOL RowanIntro_ChoiceBox(RowanIntro *manager, enum ChoicesCase choicesCase, BOOL allowCancel);

BOOL RowanIntro_DisplayTextBlock(
    RowanIntro *manager,
    u32 textID,
    enum DisplayTextBlockCase whichCase,
    int param3,
    int param4);

void RowanIntro_LoadInitialTilemaps(RowanIntro *manager);

void RowanIntro_LoadLayer3Tilemap(RowanIntro *manager);

void RowanIntro_LoadTilemap(RowanIntro *manager);

void RowanIntro_LoadSubLayer3Tilemap(RowanIntro *manager);

extern const u8 sBunearyLoadTilemapRectRawData[100];

void RowanIntro_LoadBunearySprite(RowanIntro *manager);

void RowanIntro_LoadPokeballTilemap(RowanIntro *manager);

BOOL RowanIntro_MoveBgLayer(RowanIntro *manager, enum BgLayer bgLayer, enum MoveBgLayerCases mBLCase);

void RowanIntro_ResetAvatarRunAnimation(RowanIntro *manager);

void RowanIntro_AnimateAvatarRun(RowanIntro *manager);

void RowanIntro_ResetBlending(RowanIntro *manager);

void RowanIntro_ResetAnimationCounters(RowanIntro *manager);

BOOL RowanIntro_AnimateAvatarShrink(RowanIntro *manager);

void RowanIntro_AnimateBuneary_BlendSpritePalette(RowanIntro *manager);

BOOL RowanIntro_AnimateBuneary(RowanIntro *manager, enum BunearyAnimState *state);

void RowanIntro_SetBunearyLayerPriority(RowanIntro *manager);

BOOL RowanIntro_Run(RowanIntro *manager);
