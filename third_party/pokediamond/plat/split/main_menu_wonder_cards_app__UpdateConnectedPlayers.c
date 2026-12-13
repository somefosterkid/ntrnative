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

#define HEAP_ID_MYSTERY_GIFT_APP HEAP_ID_86
#define HEAP_ID_WONDER_CARDS_APP ((enum HeapID)87) /* D/P asm value (0x57) */
#define HEAP_ID_NETWORK_ICON HEAP_ID_91
#define HEAP_SIZE_WONDER_CARDS_APP 0x20000
#define HEAP_SIZE_NETWORK_ICON 0x300
#define TEXT_BANK_MYSTERY_GIFT_MENU_DP 370 // D/P msg bank (Platinum TEXT_BANK_MYSTERY_GIFT_MENU 421)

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

BOOL sub_0202AE90(MysteryGift *mysteryGift, int pgtSlot);
BOOL sub_0202ADC8(MysteryGift *mysteryGift, int wcSlot);

enum WonderCardsAppState AskConfirmDeleteWc(ApplicationManager *appMan);
enum WonderCardsAppState AskConfirmShareWc(ApplicationManager *appMan);
enum WonderCardsAppState ReturnToWcActionsMenu(ApplicationManager *appMan);
enum WonderCardsAppState DeleteWcAndOpenNextWcActionsMenu(ApplicationManager *appMan);

BOOL DoNothing(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL PrintWondercardTitle(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL DetermineGiftStatus(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL SetupDateString(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL PrintWondercardDescription(WonderCardsAppData *appData, Window *window, TextColor color);
BOOL ov83_02231BD8(WonderCardsAppData *appData, Window *window, TextColor color);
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

extern StateTransitionMenuOptionTemplate sWonderCardActions[4];

extern StateTransitionMenuOptionTemplate sConfirmWondercardDeleteOptions[2];

extern StateTransitionMenuOptionTemplate sConfirmWondercardShareOptions[2];

extern StateTransitionMenuOptionTemplate sConfirmStartWirelessOptions[2];

extern ListMenuTemplate ov83_0223AE90;

extern ListMenuTemplate sWonderCardsAppListMenuTemplate;

void LoadWcShareScreenButtonsGraphics(WonderCardsAppData *appData);

void ResetAllSprites(WonderCardsAppData *appData);

void ShowWcShareButtons(WonderCardsAppData *appData);

void EraseStandardWindowIfInUse(Window *window, u8 skipTransfer);

void EraseMessageBoxIfInUse(Window *window, u8 skipTransfer);

void ov83_022316F0(WonderCardsAppData *appData, StateTransitionMenuOptionTemplate *entries, int numEntries, Window *window);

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

BOOL ov83_02231BD8(WonderCardsAppData *appData, Window *window, TextColor color);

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

void WonderCardsApp_ProcessStateTransitionMenuInput(ApplicationManager *appMan, enum WonderCardsAppState *state, StateTransitionFuncPtr onCancelStateTransition);

void LoadPokemonSpritesForSelectedWc(WonderCardsAppData *appData);

BOOL WonderCardsApp_Init(ApplicationManager *appMan, int *unused);

void StartDMAForFlipAnim(SysTask *sysTask, WonderCardFlipAnimManager *animMan);

void StartFlipAnim(WonderCardsAppData *appData, enum WonderCardFlipStage stage, fx32 startOffsetStep, fx32 startDOfsStep);

void CancelFlipAnim(WonderCardsAppData *appData);

BOOL RunFlipAnimFrame(WonderCardsAppData *appData);

void WonderCardsAppCallbackSaveGame(WonderCardsAppData *appData);

void UpdateShareCount(WonderCardsAppData *appData);

void HandleWCShareScreenInput(WonderCardsAppData *appData, int playerCount, enum WonderCardsAppState *state);

int WonderCardsApp_Main(ApplicationManager *appMan, enum WonderCardsAppState *state);

int PrepareSelectedWCForSharing(WonderCardsAppData *appData);

int PopEarliestReturnNetId(int *orderNums);

int CountConnectedPlayers(WonderCardsAppData *appData);

int UpdateConnectedPlayers(WonderCardsAppData *appData, Window *window)
{
    // forward declarations required to match
    int i;
    String *string;

    int numConnectedPlayers = 0;
    int numSlotsChanged = 0;

    for (i = 1; i < SHARE_MAX_PLAYERS + 1; i++) {
        TrainerInfo *tmpTrainerInfo = CommInfo_TrainerInfo(i);

        if (tmpTrainerInfo == NULL) {
            if (appData->connTrainerInfos[i]) {
                numSlotsChanged++;
            }

            appData->connTrainerInfos[i] = NULL;
            appData->orderNumbers[i] = EMPTY_ORDER_SLOT;
        } else if (appData->connTrainerInfos[i] != tmpTrainerInfo) {
            numSlotsChanged++;
            numConnectedPlayers++;
            appData->connTrainerInfos[i] = tmpTrainerInfo;
            appData->orderNumbers[i] = appData->numPlayerConnections++;
        } else {
            numConnectedPlayers++;
        }
    }

    if (numSlotsChanged == 0) {
        return numConnectedPlayers;
    }

    int orderNumbers[SHARE_MAX_PLAYERS];
    int connectedPlayersNetIds[SHARE_MAX_PLAYERS];

    orderNumbers[0] = appData->orderNumbers[1], orderNumbers[1] = appData->orderNumbers[2], orderNumbers[2] = appData->orderNumbers[3], orderNumbers[3] = appData->orderNumbers[4];
    connectedPlayersNetIds[0] = PopEarliestReturnNetId(orderNumbers);
    connectedPlayersNetIds[1] = PopEarliestReturnNetId(orderNumbers);
    connectedPlayersNetIds[2] = PopEarliestReturnNetId(orderNumbers);
    connectedPlayersNetIds[3] = PopEarliestReturnNetId(orderNumbers);

    StringTemplate *strTemplate = StringTemplate_Default(HEAP_ID_WONDER_CARDS_APP);
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, TEXT_BANK_MYSTERY_GIFT_MENU_DP, HEAP_ID_WONDER_CARDS_APP);
    int trainerInfoYOffset = 0;

    Window_FillTilemap(window, 0);

    for (i = 0; i < numConnectedPlayers; i++) {
        TrainerInfo *tmpTrainerInfo = CommInfo_TrainerInfo(connectedPlayersNetIds[i]);

        if (tmpTrainerInfo) {
            StringTemplate_SetPlayerName(strTemplate, 0, tmpTrainerInfo);
            string = MessageUtil_ExpandedString(strTemplate, msgLoader, MysteryGiftMenu_Text_TrainerNameTemplate, HEAP_ID_WONDER_CARDS_APP);

            if (TrainerInfo_Gender(tmpTrainerInfo) == GENDER_MALE) {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, trainerInfoYOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(5, 6, 0), NULL);
            } else {
                Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, trainerInfoYOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(3, 4, 0), NULL);
            }

            String_Free(string);
            StringTemplate_SetNumber(strTemplate, 0, TrainerInfo_ID(tmpTrainerInfo) & 0xFFFF, 5, PADDING_MODE_ZEROES, CHARSET_MODE_EN);

            string = MessageUtil_ExpandedString(strTemplate, msgLoader, MysteryGiftMenu_Text_TrainerIdTemplate, HEAP_ID_WONDER_CARDS_APP);

            Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 80, trainerInfoYOffset, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(14, 15, 0), NULL);
            String_Free(string);

            trainerInfoYOffset += TEXT_LINES(1) + 8;
        }
    }

    if (numConnectedPlayers) {
        Window_CopyToVRAM(window);
    }

    MessageLoader_Free(msgLoader);
    StringTemplate_Free(strTemplate);

    return numConnectedPlayers;
}

void UpdateConnectedPlayersCount(WonderCardsAppData *appData, Window *window, int newCount);

void StopWirelessCommunication(WonderCardsAppData *appData, enum WonderCardsAppState *state, enum WonderCardsAppState nextState);

extern const ApplicationManagerTemplate gMysteryGiftAppTemplate;

BOOL WonderCardsApp_Exit(ApplicationManager *appMan, int *unused);

extern const ApplicationManagerTemplate gWonderCardsAppTemplate;

void WonderCardsApp_ShowWondercard(BgConfig *bgConfig, WonderCard *wonderCard, enum HeapID heapID);
