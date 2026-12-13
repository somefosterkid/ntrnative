#include "main_menu/wonder_cards_app.h"

#include <nitro.h>
#include <string.h>

#include "constants/heap.h"
#include "constants/narc.h"
#include "constants/string.h"

#include "main_menu/main_menu_util.h"
#include "main_menu/mystery_gift_app.h"
#include "main_menu/ov97_0222D04C.h"
#include "main_menu/ov97_02232054.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "buffer_manager.h"
#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "list_menu.h"
#include "main.h"
#include "message.h"
#include "message_util.h"
#include "mystery_gift.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "palette.h"
#include "pokemon_icon.h"
#include "render_window.h"
#include "save_player.h"
#include "savedata.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "string_list.h"
#include "string_template.h"
#include "sys_task.h"
#include "sys_task_manager.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "unk_02033200.h"
#include "unk_020363E8.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"
#include "res/text/bank/mystery_gift_menu.h"
#define HEAP_ID_MYSTERY_GIFT_APP HEAP_ID_86 /* m3c: this plat snapshot numbers these heaps */
#define HEAP_ID_WONDER_CARDS_APP ((enum HeapID)87) /* D/P asm value (0x57); layer/heap_id.h has no HEAP_ID_87 */
#define HEAP_ID_NETWORK_ICON HEAP_ID_91

FS_EXTERN_OVERLAY(main_menu);

#define DIRECTION_NEXT     1
#define DIRECTION_PREVIOUS -1

#define SCROLL_REGISTER_SIZE sizeof(u16)

#define WONDERCARD_HEIGHT 168

#define CENTER_TEXT -1

#define SHARE_UNLIMITED 0xff

#define SHARE_MAX_PLAYERS 4

#define EMPTY_ORDER_SLOT 0x7fff * 0x7fff

#define BASE_TILE_SYSTEM_WINDOW_FRAME 1
#define BASE_TILE_FIELD_WINDOW_FRAME  (BASE_TILE_SYSTEM_WINDOW_FRAME + STANDARD_WINDOW_TILE_COUNT)
#define BASE_TILE_MESSAGE_BOX_FRAME   (BASE_TILE_FIELD_WINDOW_FRAME + STANDARD_WINDOW_TILE_COUNT)
#define BASE_TILE_WINDOWS_START       (BASE_TILE_MESSAGE_BOX_FRAME + SCROLLING_MESSAGE_BOX_TILE_COUNT)

// Make sure to update the TILESET_SIZE constants if you edit the tilesets
#define WC_SHARE_SCREEN_TILESET_SIZE   96
#define WC_SHARE_SCREEN_TILEMAP_WIDTH  (HW_LCD_WIDTH / 8)
#define WC_SHARE_SCREEN_TILEMAP_HEIGHT (HW_LCD_HEIGHT / 8)
#define WC_FRONT_BACK_TILESET_SIZE     384
#define WC_FRONT_TILEMAP_WIDTH         (HW_LCD_WIDTH / 8)
#define WC_FRONT_TILEMAP_HEIGHT        (HW_LCD_HEIGHT / 8)
#define WC_BACK_TILEMAP_WIDTH          (HW_LCD_WIDTH / 8)
#define WC_BACK_TILEMAP_HEIGHT         (HW_LCD_HEIGHT / 8)
#define WC_APP_BG_TILESET_SIZE         16
#define WC_APP_BG_TILEMAP_WIDTH        (HW_LCD_WIDTH / 8)
#define WC_APP_BG_TILEMAP_HEIGHT       (HW_LCD_HEIGHT / 8)

enum WonderCardsAppWindow {
    WC_FRONT_TEXT_WONDER_CARD = 0,
    WC_FRONT_TEXT_DATE_RECEIVED,
    WC_FRONT_GIFT_STATUS,
    WC_FRONT_WONDERCARD_TITLE,
    WC_FRONT_RECEIVED_DATE,
    WC_BACK_DESCRIPTION,
    WC_BACK_SHARES_LEFT,
    MSG_BOX_TEXT_WONDER_CARD,
    MSG_BOX_WC_ACTIONS_MENU,
    MSG_BOX_CONFIRM_WC_DELETE,
    MSG_BOX_CONFIRM_WC_SHARE,
    WC_SHARING_TEXT_PAL_DISTRIBUTION_REGISTRATION,
    WC_SHARING_TEXT_CURRENT_ENTRIES,
    WC_SHARING_TEXT_SEND,
    WC_SHARING_TEXT_CANCEL,
    WC_SHARING_ENTRIES_COUNT,
    WC_SHARING_PLAYER_INFO,
    MSG_BOX_DISTRIBUTION_UNDER_WAY,
    MSG_BOX_DISTRIBUTION_SUCCESSFUL,
    NUM_WC_APP_WINDOWS,
};

enum WonderCardsAppState {
    WC_APP_STATE_LOAD_FROM_SAVE = 0,
    WC_APP_STATE_INIT_GRAPHICS,
    WC_APP_STATE_LOAD_GRAPHICS,
    WC_APP_STATE_SELECT_WONDERCARD,
    WC_APP_STATE_SHOW_WONDERCARD_ACTIONS,
    WC_APP_STATE_WAIT_FOR_MENU_CHOICE,
    WC_APP_STATE_START_FLIP_WC_TO_BACK,
    WC_APP_STATE_WAIT_WC_FLIP_TO_BACK_HALFWAY,
    WC_APP_STATE_SHOW_WONDERCARD_BACK,
    WC_APP_STATE_START_FLIP_WC_TO_FRONT,
    WC_APP_STATE_WAIT_WC_FLIP_TO_FRONT_HALFWAY,
    WC_APP_STATE_CLOSE_WINDOWS,
    WC_APP_STATE_WAIT_CONFIRM_DELETION,
    WC_APP_STATE_WAIT_CONFIRM_START_WIRELESS,
    WC_APP_STATE_ASK_START_WIRELESS_TO_SHARE_WC,
    WC_APP_STATE_START_TRANSITION_TO_WC_SHARE_SCREEN,
    WC_APP_STATE_SHOW_WC_SHARE_SCREEN,
    WC_APP_STATE_PREPARE_FOR_SHARING,
    WC_APP_STATE_WAIT_FOR_PLAYERS,
    WC_APP_STATE_RETURN_AFTER_COMM_MAN_EXIT,
    WC_APP_STATE_RETURN_TO_WC_ACTIONS,
    WC_APP_STATE_DISTRIBUTION_UNDERWAY,
    WC_APP_STATE_WAIT_FOR_COMM_MAN_EXIT,
    WC_APP_STATE_START_COMM_SYNC,
    WC_APP_STATE_WAIT_FOR_COMM_SYNC,
    WC_APP_STATE_DISTRIBUTION_SUCCESSFUL,
    WC_APP_STATE_NO_MORE_WONDERCARDS,
    WC_APP_STATE_WAIT_FOR_SCREEN_TRANSITION,
    WC_APP_STATE_EXIT,
    WC_APP_STATE_UNUSED,
    NUM_WC_APP_STATES,
};

enum WonderCardsAppScreen {
    WC_SCREEN_WONDERCARD_FRONT = 0,
    WC_SCREEN_WONDERCARD_BACK,
    WC_MESSAGE_BOX, // Not a separate screen, used for message boxes that shouldn't always be shown on each screen
    WC_SCREEN_WONDERCARD_SHARING,
};

enum WonderCardAction {
    WC_ACTION_INFO = 0,
    WC_ACTION_SHARE,
    WC_ACTION_TRASH,
    WC_ACTION_EXIT,
    NUM_WC_ACTIONS,
};

enum WonderCardShareBtn {
    WC_SHARE_BTN_SEND = 0,
    WC_SHARE_BTN_CANCEL,
};

enum WonderCardShareAction {
    WC_SHARE_ACTION_NONE = 0,
    WC_SHARE_ACTION_SEND,
    WC_SHARE_ACTION_EXIT,
    WC_SHARE_ACTION_PLAY_SOUND,
};

enum WonderCardFlipStage {
    WC_FLIP_STAGE_GROWING = 0,
    WC_FLIP_STAGE_SHRINKING,
};

typedef struct WonderCardsAppData WonderCardsAppData;

typedef BOOL (*WcAppWindowSetupFuncPtr)(WonderCardsAppData *, Window *, TextColor);
typedef enum WonderCardsAppState (*StateTransitionFuncPtr)(ApplicationManager *);
typedef void (*WcAppMainCallbackFuncPtr)(WonderCardsAppData *);

typedef struct WonderCardFlipAnimManager {
    u16 scrollsBuffers[2][HW_LCD_HEIGHT * 4];
    BufferManager *bufferManager;
    SysTask *sysTask;
    fx32 offsetStep;
    fx32 deltaOffsetStep;
    BOOL running;
    BOOL animStage;
} WonderCardFlipAnimManager;

typedef struct WonderCardsAppWindowTemplate {
    enum WonderCardsAppScreen screen;
    int tilemapLeft;
    int tilemapTop;
    int width;
    int height;
    int font;
    int textColor;
    union {
        enum FontAttribute fontAttribute;
        int colorIndex;
    } bgColor;
    u32 entryID;
    WcAppWindowSetupFuncPtr setup;
    int leftMarginSize;
    int topMarginSize;
} WonderCardsAppWindowTemplate;

typedef struct StateTransitionMenuOptionTemplate {
    int textEntryID;
    union {
        enum WonderCardsAppState targetState; //!< Used when the state transition is handled by the main function
        StateTransitionFuncPtr transitionFunc; //!< Used when some action needs to be performed outside of the main function before changing the state, typically showing a message box and/or menu
        u32 asU32;
    } stateChange;
} StateTransitionMenuOptionTemplate;

struct WonderCardsAppData {
    enum HeapID heapID;
    MysteryGiftAppData mysteryGiftAppData;
    BgConfig *bgConfig;
    StringTemplate *strTemplate;
    MessageLoader *msgLoader;

    // These two arrays have an extra element for some reason
    Window windows[NUM_WC_APP_WINDOWS + 1];
    int windowBasetiles[NUM_WC_APP_WINDOWS + 1];

    int messageBoxBaseTile;
    void *messageBoxTemplate;
    MysteryGift *mysteryGift;
    SaveData *saveData;
    Options *options;
    int msgBoxFrame;
    int unused_2C10;
    WonderCard *wonderCards[NUM_WONDERCARD_SLOTS];
    int selectedWondercardSlot;
    int currentScreen;
    ListMenu *listMenu;
    StringList *strList;
    Window messageBox;
    Window standardWindow;
    int nextWindowBasetile;
    int connectedPlayersCount;
    u32 unused_2C58[4];

    /*
     * The index for these is the network ID of the players you're sharing the WC with.
     * Since network ID 0 is the current player, there is a unused slot at index 0.
     */
    TrainerInfo *connTrainerInfos[1 + SHARE_MAX_PLAYERS];
    int orderNumbers[1 + SHARE_MAX_PLAYERS];

    int prevConnPlayersCount;
    int shouldSendWc;
    void (*unused_2C98)(void *);
    int numPlayerConnections;
    int queuedState;
    SpriteList *spriteList;
    G2dRenderer g2dRenderer;
    SpriteResourceCollection *spriteResourceCollections[SPRITE_RESOURCE_MAX];
    SpriteResource *spriteResources[SPRITE_RESOURCE_MAX];
    SpriteResourcesHeader spriteResourceHeader;
    Sprite *shareScreenBtnSprites[2];
    Sprite *selectedWcSprites[NUM_WONDERCARD_SPRITES];
    WonderCard currentWonderCard;
    WonderCardFlipAnimManager flipAnimMan;
    WcAppMainCallbackFuncPtr mainCallback;
    int shareScreenSelectedBtn;
    WaitDial *waitDial;
};

enum WonderCardsAppState AskConfirmDeleteWc(ApplicationManager *appMan);
enum WonderCardsAppState AskConfirmShareWc(ApplicationManager *appMan);
enum WonderCardsAppState ReturnToWcActionsMenu(ApplicationManager *appMan);
enum WonderCardsAppState DeleteWcAndOpenNextWcActionsMenu(ApplicationManager *appMan);

BOOL DoNothing(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL PrintWondercardTitle(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL DetermineGiftStatus(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL SetupDateString(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL PrintWondercardDescription(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL SetupRemainingSharesCount(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL InitWondercardActionsMenu(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL InitConfirmWondercardDeleteMenu(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL InitConfirmWondercardShareMenu(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL SetupEntriesCount(WonderCardsAppData *appData, Window *window, TextColor color);

void WonderCardsApp_CloseListMenu(WonderCardsAppData *appData);
int UpdateConnectedPlayers(WonderCardsAppData *appData, Window *window);
void UpdateConnectedPlayersCount(WonderCardsAppData *appData, Window *window, int count);
void StopWirelessCommunication(WonderCardsAppData *appData, enum WonderCardsAppState *state, enum WonderCardsAppState nextState);
int ShowWindowFromTemplateIndex(WonderCardsAppData *appData, Window *window, int windowTemplateIdx, int baseTile);
void LoadWondercardGraphics(WonderCardsAppData *appData, enum WonderCardsAppScreen screen);
int GetNextOccupiedWcSlot(WonderCardsAppData *appData, int currentSlot, int direction);
void ShowWindowsForScreen(WonderCardsAppData *appData, BOOL unused, enum WonderCardsAppScreen screen);
int PrepareSelectedWCForSharing(WonderCardsAppData *appData);
void LoadPokemonSpritesForSelectedWc(WonderCardsAppData *appData);
void ResetAllSprites(WonderCardsAppData *appData);
int CountConnectedPlayers(WonderCardsAppData *appData);

extern WonderCardsAppWindowTemplate sWonderCardsAppWindows[NUM_WC_APP_WINDOWS];

extern StateTransitionMenuOptionTemplate sWonderCardActions[];

extern StateTransitionMenuOptionTemplate sConfirmWondercardDeleteOptions[2];

extern StateTransitionMenuOptionTemplate sConfirmWondercardShareOptions[2];

extern StateTransitionMenuOptionTemplate sConfirmStartWirelessOptions[2];

extern ListMenuTemplate sWonderCardsAppListMenuTemplate;

void LoadWcShareScreenButtonsGraphics(WonderCardsAppData *appData);

void ResetAllSprites(WonderCardsAppData *appData);

void ShowWcShareButtons(WonderCardsAppData *appData);

void EraseStandardWindowIfInUse(Window *window, u8 skipTransfer);

void EraseMessageBoxIfInUse(Window *window, u8 skipTransfer);

void MakeStateChangeListMenuFromEntryTemplates(WonderCardsAppData *appData, StateTransitionMenuOptionTemplate *entries, int numEntries, Window *window, int startCursorPos);

void PrintTextEntryToWindow(Window *window, int textEntryID);

void LoadWcShareScreenBackground(BgConfig *bgConfig);

enum WonderCardsAppState AskConfirmShareWc(ApplicationManager *appMan);

enum WonderCardsAppState AskConfirmDeleteWc(ApplicationManager *appMan);

enum WonderCardsAppState DeleteWcAndOpenNextWcActionsMenu(ApplicationManager *appMan);

enum WonderCardsAppState ReturnToWcActionsMenu(ApplicationManager *appMan);

void WonderCardsApp_CloseListMenu(WonderCardsAppData *appData);

BOOL DoNothing(WonderCardsAppData *appData, Window *window, TextColor color);

BOOL PrintWondercardTitle(WonderCardsAppData *appData, Window *windwow, TextColor color);

BOOL DetermineGiftStatus(WonderCardsAppData *appData, Window *window, TextColor color);

BOOL SetupDateString(WonderCardsAppData *appData, Window *window, TextColor color);

BOOL PrintWondercardDescription(WonderCardsAppData *appData, Window *window, TextColor color);

BOOL SetupRemainingSharesCount(WonderCardsAppData *appData, Window *window, TextColor color);

BOOL InitWondercardActionsMenu(WonderCardsAppData *appData, Window *window, TextColor unused);

BOOL InitConfirmWondercardDeleteMenu(WonderCardsAppData *appData, Window *window, TextColor unused);

BOOL InitConfirmWondercardShareMenu(WonderCardsAppData *appData, Window *window, TextColor unused);

BOOL AskConfirmStartWireless(WonderCardsAppData *appData, Window *window, TextColor unused);

BOOL SetupEntriesCount(WonderCardsAppData *appData, Window *window, TextColor unused);

void DoScreenTransitionToState(WonderCardsAppData *appData, enum FadeType fadeType, enum WonderCardsAppState nextState, enum WonderCardsAppState *state);

void ShowWindowsForScreen(WonderCardsAppData *appData, BOOL unused, enum WonderCardsAppScreen screen);

int ShowWindowFromTemplateIndex(WonderCardsAppData *appData, Window *window, int windowTemplateIdx, int baseTile);

int GetNextOccupiedWcSlot(WonderCardsAppData *appData, int current, int direction);

void LoadTilemapBufferFromNarc(WonderCardsAppData *appData, u32 narcMemberIdx, u32 bgLayer, u32 size);

void LoadWondercardGraphics(WonderCardsAppData *appData, enum WonderCardsAppScreen screen);

void ProcessStateTransitionMenuInput(ApplicationManager *appMan, enum WonderCardsAppState *state, StateTransitionFuncPtr onCancelStateTransition);

void LoadPokemonSpritesForSelectedWc(WonderCardsAppData *appData);

BOOL WonderCardsApp_Init(ApplicationManager *appMan, int *unused);

void StartDMAForFlipAnim(SysTask *sysTask, WonderCardFlipAnimManager *animMan);

void StartFlipAnim(WonderCardsAppData *appData, enum WonderCardFlipStage stage, fx32 startOffsetStep, fx32 startDOfsStep);

void CancelFlipAnim(WonderCardsAppData *appData);

BOOL RunFlipAnimFrame(WonderCardsAppData *appData);

void WonderCardsAppCallbackSaveGame(WonderCardsAppData *appData);

void UpdateShareCount(WonderCardsAppData *appData);

void HandleWCShareScreenInput(WonderCardsAppData *appData, int playerCount, enum WonderCardsAppState *state);

int WonderCardsApp_Main(ApplicationManager *appMan, enum WonderCardsAppState *state)
{
    WonderCardsAppData *appData = ApplicationManager_Data(appMan);

    switch (*state) {
    case WC_APP_STATE_LOAD_FROM_SAVE:
        appData->saveData = ((ApplicationArgs *)ApplicationManager_Args(appMan))->saveData;
        appData->mysteryGift = SaveData_GetMysteryGift(appData->saveData);
        appData->options = SaveData_GetOptions(appData->saveData);
        appData->msgBoxFrame = Options_Frame(appData->options);

        appData->wonderCards[0] = MysteryGift_TryGetWonderCard(appData->mysteryGift, 0);
        appData->wonderCards[1] = MysteryGift_TryGetWonderCard(appData->mysteryGift, 1);
        appData->wonderCards[2] = MysteryGift_TryGetWonderCard(appData->mysteryGift, 2);

        appData->selectedWondercardSlot = GetNextOccupiedWcSlot(appData, appData->selectedWondercardSlot, DIRECTION_NEXT);
        *state = WC_APP_STATE_INIT_GRAPHICS;
        break;
    case WC_APP_STATE_INIT_GRAPHICS:
        ov97_02232054();
        ov97_02232074(appData->bgConfig);
        *state = WC_APP_STATE_LOAD_GRAPHICS;
        break;
    case WC_APP_STATE_LOAD_GRAPHICS:
        Text_ResetAllPrinters();
        LoadWondercardGraphics(appData, WC_SCREEN_WONDERCARD_FRONT);
        Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(15), HEAP_ID_WONDER_CARDS_APP);
        LoadStandardWindowGraphics(appData->bgConfig, BG_LAYER_MAIN_0, BASE_TILE_SYSTEM_WINDOW_FRAME, 13, STANDARD_WINDOW_SYSTEM, HEAP_ID_WONDER_CARDS_APP);
        LoadStandardWindowGraphics(appData->bgConfig, BG_LAYER_MAIN_0, BASE_TILE_FIELD_WINDOW_FRAME, 14, STANDARD_WINDOW_FIELD, HEAP_ID_WONDER_CARDS_APP);
        LoadMessageBoxGraphics(appData->bgConfig, BG_LAYER_MAIN_0, BASE_TILE_MESSAGE_BOX_FRAME, 10, appData->msgBoxFrame, HEAP_ID_WONDER_CARDS_APP);

        ShowWindowsForScreen(appData, 1, WC_SCREEN_WONDERCARD_FRONT);
        DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_IN, WC_APP_STATE_SELECT_WONDERCARD, state);
        break;
    case WC_APP_STATE_SELECT_WONDERCARD: {
        int selectedWcSlot = appData->selectedWondercardSlot;

        if (JOY_NEW(PAD_KEY_UP)) {
            selectedWcSlot = GetNextOccupiedWcSlot(appData, appData->selectedWondercardSlot, DIRECTION_PREVIOUS);
        } else if (JOY_NEW(PAD_KEY_DOWN)) {
            selectedWcSlot = GetNextOccupiedWcSlot(appData, appData->selectedWondercardSlot, DIRECTION_NEXT);
        } else if (JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_OUT, WC_APP_STATE_EXIT, state);
        } else if (JOY_NEW(PAD_BUTTON_A)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            *state = WC_APP_STATE_SHOW_WONDERCARD_ACTIONS;
        }

        if (appData->selectedWondercardSlot != selectedWcSlot) {
            Sound_PlayEffect(SEQ_SE_DP_CARD2_sseq);
            appData->selectedWondercardSlot = selectedWcSlot;
            ShowWindowsForScreen(appData, 1, WC_SCREEN_WONDERCARD_FRONT);
        }
        break;
    }
    case WC_APP_STATE_SHOW_WONDERCARD_ACTIONS:
        appData->nextWindowBasetile = ShowWindowFromTemplateIndex(appData, &appData->messageBox, MSG_BOX_TEXT_WONDER_CARD, 640);
        ShowWindowFromTemplateIndex(appData, &appData->standardWindow, MSG_BOX_WC_ACTIONS_MENU, appData->nextWindowBasetile);
        *state = WC_APP_STATE_WAIT_FOR_MENU_CHOICE;
        break;
    case WC_APP_STATE_WAIT_FOR_MENU_CHOICE:
        ProcessStateTransitionMenuInput(appMan, state, NULL);

        if (JOY_NEW(PAD_BUTTON_B)) {
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            *state = WC_APP_STATE_CLOSE_WINDOWS;
        }
        break;
    case WC_APP_STATE_START_FLIP_WC_TO_BACK:
        Sound_PlayEffect(SEQ_SE_DP_CARD2_sseq);
        GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, FALSE);
        EraseMessageBoxIfInUse(&appData->messageBox, FALSE);
        EraseStandardWindowIfInUse(&appData->standardWindow, FALSE);
        StartFlipAnim(appData, WC_FLIP_STAGE_SHRINKING, 1 * FX32_ONE, 0.025 * FX32_ONE);
        *state = WC_APP_STATE_WAIT_WC_FLIP_TO_BACK_HALFWAY;
        break;
    case WC_APP_STATE_WAIT_WC_FLIP_TO_BACK_HALFWAY:
        if (RunFlipAnimFrame(appData)) {
            ShowWindowsForScreen(appData, 1, WC_SCREEN_WONDERCARD_BACK);
            StartFlipAnim(appData, WC_FLIP_STAGE_GROWING, 1800 * FX32_ONE, 900 * FX32_ONE);
            *state = WC_APP_STATE_SHOW_WONDERCARD_BACK;
        }
        break;
    case WC_APP_STATE_SHOW_WONDERCARD_BACK:
        RunFlipAnimFrame(appData);

        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            Sound_PlayEffect(SEQ_SE_DP_CARD2_sseq);
            StartFlipAnim(appData, WC_FLIP_STAGE_SHRINKING, 1 * FX32_ONE, 0.025 * FX32_ONE);
            *state = WC_APP_STATE_START_FLIP_WC_TO_FRONT;
        }
        break;
    case WC_APP_STATE_START_FLIP_WC_TO_FRONT:
        if (RunFlipAnimFrame(appData)) {
            ShowWindowsForScreen(appData, 1, WC_SCREEN_WONDERCARD_FRONT);
            StartFlipAnim(appData, WC_FLIP_STAGE_GROWING, 1800 * FX32_ONE, 900 * FX32_ONE);
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, FALSE);
            *state = WC_APP_STATE_WAIT_WC_FLIP_TO_FRONT_HALFWAY;
        }
        break;
    case WC_APP_STATE_WAIT_WC_FLIP_TO_FRONT_HALFWAY:
        if (RunFlipAnimFrame(appData)) {
            Window_DrawMessageBoxWithScrollCursor(&appData->messageBox, FALSE, BASE_TILE_MESSAGE_BOX_FRAME, 10);
            Window_DrawStandardFrame(&appData->standardWindow, FALSE, BASE_TILE_FIELD_WINDOW_FRAME, 14);
            GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, TRUE);
            CancelFlipAnim(appData);
            *state = WC_APP_STATE_WAIT_FOR_MENU_CHOICE;
        }
        break;
    case WC_APP_STATE_CLOSE_WINDOWS:
        WonderCardsApp_CloseListMenu(appData);
        EraseMessageBoxIfInUse(&appData->messageBox, FALSE);
        Window_ClearAndCopyToVRAM(&appData->messageBox);
        Window_Remove(&appData->messageBox);
        *state = WC_APP_STATE_SELECT_WONDERCARD;
        break;
    case WC_APP_STATE_WAIT_CONFIRM_DELETION:
        ProcessStateTransitionMenuInput(appMan, state, ReturnToWcActionsMenu);
        break;
    case WC_APP_STATE_WAIT_CONFIRM_START_WIRELESS:
        ProcessStateTransitionMenuInput(appMan, state, ReturnToWcActionsMenu);
        break;
    case WC_APP_STATE_ASK_START_WIRELESS_TO_SHARE_WC:
        AskConfirmStartWireless(appData, &appData->standardWindow, TEXT_COLOR(1, 2, 0));
        *state = WC_APP_STATE_WAIT_CONFIRM_START_WIRELESS;
        break;
    case WC_APP_STATE_START_TRANSITION_TO_WC_SHARE_SCREEN:
        DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_OUT, WC_APP_STATE_SHOW_WC_SHARE_SCREEN, state);
        break;
    case WC_APP_STATE_SHOW_WC_SHARE_SCREEN:
        WonderCardsApp_CloseListMenu(appData);
        EraseMessageBoxIfInUse(&appData->messageBox, FALSE);
        Window_ClearAndCopyToVRAM(&appData->messageBox);
        Window_Remove(&appData->messageBox);
        ShowWindowsForScreen(appData, 0, WC_SCREEN_WONDERCARD_SHARING);
        LoadWcShareScreenBackground(appData->bgConfig);
        LoadWcShareScreenButtonsGraphics(appData);
        ShowWcShareButtons(appData);
        *state = WC_APP_STATE_PREPARE_FOR_SHARING;
        break;
    case WC_APP_STATE_PREPARE_FOR_SHARING:
        PrepareSelectedWCForSharing(appData);
        NetworkIcon_Init();
        DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_IN, WC_APP_STATE_WAIT_FOR_PLAYERS, state);
        break;
    case WC_APP_STATE_WAIT_FOR_PLAYERS: {
        int connectedPlayersCount = 0;

        if (CommSys_IsPlayerConnected(0)) {
            sub_02034150(&appData->mysteryGiftAppData.eventData.header);

            connectedPlayersCount = UpdateConnectedPlayers(appData, &appData->windows[WC_SHARING_PLAYER_INFO]);

            if (connectedPlayersCount == 0 && appData->prevConnPlayersCount) {
                Window_FillTilemap(&appData->windows[WC_SHARING_PLAYER_INFO], 0);
                Window_CopyToVRAM(&appData->windows[WC_SHARING_PLAYER_INFO]);
                appData->prevConnPlayersCount = 0;
            }

            UpdateConnectedPlayersCount(appData, &appData->windows[WC_SHARING_ENTRIES_COUNT], connectedPlayersCount);
            appData->prevConnPlayersCount = connectedPlayersCount;
        }

        HandleWCShareScreenInput(appData, connectedPlayersCount, state);
        break;
    }
    case WC_APP_STATE_RETURN_AFTER_COMM_MAN_EXIT:
        DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_OUT, WC_APP_STATE_RETURN_TO_WC_ACTIONS, state);
        break;
    case WC_APP_STATE_RETURN_TO_WC_ACTIONS:
        ResetAllSprites(appData);
        EraseMessageBoxIfInUse(&appData->messageBox, FALSE);
        EraseStandardWindowIfInUse(&appData->standardWindow, FALSE);
        ShowWindowsForScreen(appData, 1, WC_SCREEN_WONDERCARD_FRONT);
        Font_LoadTextPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(15), HEAP_ID_WONDER_CARDS_APP);
        DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_IN, WC_APP_STATE_SHOW_WONDERCARD_ACTIONS, state);
        break;
    case WC_APP_STATE_WAIT_FOR_COMM_MAN_EXIT:
        if (CommManager_IsInitialized() == FALSE) {
            *state = appData->queuedState;
        }
        break;
    case WC_APP_STATE_DISTRIBUTION_UNDERWAY:
        if (--appData->shouldSendWc == FALSE) {
            MainMenuUtil_EncryptWonderCard(&appData->mysteryGiftAppData.eventData, &appData->currentWonderCard, appData->heapID);
            ov97_0222D1F0((const void *)&appData->currentWonderCard, sizeof(WonderCard));
            UpdateShareCount(appData);
            *state = WC_APP_STATE_START_COMM_SYNC;
        }
        break;
    case WC_APP_STATE_START_COMM_SYNC:
        if (MainMenuUtil_GetSavingStatus() == MAIN_MENU_UTIL_SAVING_IDLE) {
            CommTiming_StartSync(0x93);
            *state = WC_APP_STATE_WAIT_FOR_COMM_SYNC;
        }
        break;
    case WC_APP_STATE_WAIT_FOR_COMM_SYNC:
        if (CountConnectedPlayers(appData) == 0 || CommTiming_IsSyncState(0x93) == TRUE) {
            MainMenuUtil_ContinueSaving();
            ShowWindowFromTemplateIndex(appData, &appData->messageBox, MSG_BOX_DISTRIBUTION_SUCCESSFUL, 640);
            DestroyWaitDial(appData->waitDial);
            StopWirelessCommunication(appData, state, WC_APP_STATE_DISTRIBUTION_SUCCESSFUL);
        }
        break;
    case WC_APP_STATE_DISTRIBUTION_SUCCESSFUL:
        if (JOY_NEW(PAD_BUTTON_A | PAD_BUTTON_B)) {
            *state = WC_APP_STATE_RETURN_AFTER_COMM_MAN_EXIT;
        }
        break;
    case WC_APP_STATE_NO_MORE_WONDERCARDS:
        DoScreenTransitionToState(appData, FADE_TYPE_BRIGHTNESS_OUT, WC_APP_STATE_EXIT, state);
        break;
    case WC_APP_STATE_WAIT_FOR_SCREEN_TRANSITION:
        if (IsScreenFadeDone()) {
            *state = appData->queuedState;
        }
        break;
    case WC_APP_STATE_EXIT:
        ResetAllSprites(appData);
        CancelFlipAnim(appData);
        return TRUE;
        break;
    case WC_APP_STATE_UNUSED:
        break;
    default:
        // Should never be reached
        break;
    }

    if (appData->spriteList != NULL) {
        SpriteList_Update(appData->spriteList);
    }

    MainMenuUtil_UpdateSprites();

    if (appData->mainCallback) {
        appData->mainCallback(appData);
    }

    return FALSE;
}

int PrepareSelectedWCForSharing(WonderCardsAppData *appData);

int PopEarliestReturnNetId(int *orderNums);

int CountConnectedPlayers(WonderCardsAppData *appData);

int UpdateConnectedPlayers(WonderCardsAppData *appData, Window *window);

void UpdateConnectedPlayersCount(WonderCardsAppData *appData, Window *window, int newCount);

void StopWirelessCommunication(WonderCardsAppData *appData, enum WonderCardsAppState *state, enum WonderCardsAppState nextState);

extern const ApplicationManagerTemplate gMysteryGiftAppTemplate;

BOOL WonderCardsApp_Exit(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate gWonderCardsAppTemplate;

void WonderCardsApp_ShowWondercard(BgConfig *bgConfig, WonderCard *wonderCard, enum HeapID heapID);
