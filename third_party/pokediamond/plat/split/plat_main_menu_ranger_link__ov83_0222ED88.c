#include "main_menu/ranger_link.h"

#include <nitro.h>

#include "constants/charcode.h"
#include "constants/graphics.h"
#include "constants/versions.h"

#include "applications/title_screen.h"
#include "main_menu/main_menu_util.h"
#include "main_menu/ov97_02232DC8.h"
#include "main_menu/ov97_02233408.h"
#include "main_menu/struct_ov97_02232E38.h"
#include "main_menu/struct_ov97_022335A8.h"
#include "main_menu/wonder_cards_app.h"
#include "pch/global_pch.h"
#include "savedata/save_table.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "gx_layers.h"
#include "heap.h"
#include "main.h"
#include "message.h"
#include "message_util.h"
#include "mystery_gift.h"
#include "network_icon.h"
#include "overlay_manager.h"
#include "pokedex.h"
#include "render_window.h"
#include "rtc.h"
#include "save_player.h"
#include "savedata.h"
#include "sound.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_template.h"
#include "system.h"
#include "text.h"
#include "text_banks.h"
#include "trainer_info.h"
#include "unk_02033200.h"

#include "res/graphics/main_menu/main_menu_graphics.naix"
#include "res/text/bank/main_menu_alerts.h"
#include "res/text/bank/mystery_gift_menu.h"

FS_EXTERN_OVERLAY(game_opening);

#define BASE_TILE_STANDARD_WINDOW_FRAME 1
#define BASE_TILE_MESSAGE_BOX_FRAME     (BASE_TILE_STANDARD_WINDOW_FRAME + STANDARD_WINDOW_TILE_COUNT)
#define WINDOW_CONTENT_TILES_START      (BASE_TILE_MESSAGE_BOX_FRAME + SCROLLING_MESSAGE_BOX_TILE_COUNT)

typedef struct RangerPlatinumCharcodePair {
    u16 rangerCharcode;
    charcode_t platinumCharcode;
} RangerPlatinumCharcodePair;

enum RangerLinkMainState {
    RANGER_LINK_STATE_INIT = 0,
    RANGER_LINK_STATE_DEX_REQUIRED_ALERT,
    RANGER_LINK_STATE_CHECK_PGT_SPACE,
    RANGER_LINK_STATE_WAIT_EXIT_DELIVERY_MAN_ALERT,
    RANGER_LINK_STATE_HANDLE_WIRELESS,
    RANGER_LINK_STATE_SHOW_WONDERCARD,
    RANGER_LINK_STATE_WAIT_PLAYER_EXIT_WONDERCARD,
    RANGER_LINK_STATE_UNUSED_7,
    RANGER_LINK_STATE_UNUSED_8,
    RANGER_LINK_STATE_UNUSED_9,
    RANGER_LINK_STATE_UNUSED_10,
    RANGER_LINK_STATE_RESET_SYSTEM,
    RANGER_LINK_STATE_EXIT,
    RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION,
    RANGER_LINK_STATE_UNUSED_14
};

enum RangerLinkRangerCommState {
    RANGER_COMM_STATE_INIT = 0,
    RANGER_COMM_STATE_WAIT_READY,
    RANGER_COMM_STATE_2,
    RANGER_COMM_STATE_3,
    RANGER_COMM_STATE_4,
    RANGER_COMM_STATE_UNUSED_5,
    RANGER_COMM_STATE_UNUSED_6,
    RANGER_COMM_STATE_7,
    RANGER_COMM_STATE_8,
    RANGER_COMM_STATE_9,
    RANGER_COMM_STATE_WAIT_RANGER_RESPONSE,
    RANGER_COMM_STATE_11,
    RANGER_COMM_STATE_12,
    RANGER_COMM_STATE_13,
    RANGER_COMM_STATE_14,
    RANGER_COMM_STATE_15,
    RANGER_COMM_STATE_16,
    RANGER_COMM_STATE_17,
    RANGER_COMM_STATE_18,
    RANGER_COMM_STATE_TRANSFER_COMPLETED,
    RANGER_COMM_STATE_WAIT_TRANSFER_COMPLETED,
    RANGER_COMM_STATE_UNUSED_21,
    RANGER_COMM_STATE_GOTO_CONNECTION_LOST,
    RANGER_COMM_STATE_CONNECTION_LOST,
    RANGER_COMM_STATE_UNUSED_24,
    RANGER_COMM_STATE_UNUSED_25,
    RANGER_COMM_STATE_CONNECTION_CANCELED,
    RANGER_COMM_STATE_DONE,
    RANGER_COMM_STATE_SHUTDOWN_WIRELESS_AND_REBOOT,
    RANGER_COMM_STATE_29,
    RANGER_COMM_STATE_30
};

enum RangerLinkRangerCommStatus {
    RANGER_COMM_STATUS_CONTINUE = 0,
    RANGER_COMM_STATUS_AWAITING_RANGER,
    RANGER_COMM_STATUS_UNUSED_2,
    RANGER_COMM_STATUS_UNUSED_3,
    RANGER_COMM_STATUS_TRANSFER_COMPLETED,
    RANGER_COMM_STATUS_CONNECTION_CANCELED,
};

typedef struct RangerLinkManager {
    enum HeapID heapID;
    BgConfig *bgConfig;
    SaveData *saveData;
    Pokedex *pokedex;
    TrainerInfo *trainerInfo;
    Options *options;
    Window stdWindow;
    Window messageBoxWindow;
    Window appNumberStdWindow;
    MainMenuWindow messageBox;
    MainMenuWindow manaphyEggTransferWindow;
    MainMenuWindow playerCommsDetails;
    int nextWindowBasetile;
    BOOL wirelessStarted;
    int unused_14C;
    int wirelessStatus;
    int unused_154;
    int wirelessActive;
    enum RangerLinkRangerCommState wirelessState;
    int timeout;
    int unk_164;
    int unk_168;
    u8 wirelessCommBuffer[12288];
    ApplicationManager *appMan;
    Sprite *downloadArrow;
    MysteryGift *mysteryGift;
    int unused_3178;
    int deliveryManOverloadedPrinterID;
    WonderCard manaphyEggWonderCard;
    WaitDial *waitDial;
} RangerLinkManager;

// never modified but can't be made const
extern RangerPlatinumCharcodePair sRangerPlatinumCharcodesMapping[291];

extern enum RangerLinkRangerCommState gDummyRangerLinkWirelessState; // required for matching (???), can't be made static

void ShowPlayerCommsDetails(RangerLinkManager *param0);
void LoadBottomScreenBGGraphics(RangerLinkManager *param0);
enum RangerLinkRangerCommStatus DoRangerComm(RangerLinkManager *param0);
MysteryGift *SaveData_GetMysteryGift(SaveData *saveData);

u16 ConvertPlatinumCharcodeToRanger(charcode_t platinumCharcode);

void TrainerIDToRangerString(u16 *dest, int id);

extern u16 sRangerCharsTrainerName[TRAINER_NAME_LEN + 1];

extern u16 sRangerCharsTrainerID[10];

extern u8 Unk_ov97_0223E53C[42];

extern UnkStruct_ov97_02232E38 WirelessCommInfo;

void TrainerInfoToRangerStrings(RangerLinkManager *param0);

void InitAndLoadGraphics(RangerLinkManager *param0);

void LoadBottomScreenBGGraphics(RangerLinkManager *param0);

BOOL ShowDexRequiredAlert(RangerLinkManager *param0);

void ShowWindowsAndDownloadArrow(RangerLinkManager *param0);

void ShowPlayerCommsDetails(RangerLinkManager *param0);

void FreeApplicationResources(ApplicationManager *appMan)
{
    RangerLinkManager *rangerLinkMan = ApplicationManager_Data(appMan);

    MainMenuUtil_FreeSprites();

    if (Window_IsInUse(&rangerLinkMan->stdWindow) == TRUE) {
        Window_ClearAndCopyToVRAM(&rangerLinkMan->stdWindow);
        Window_Remove(&rangerLinkMan->stdWindow);
        Window_ClearAndCopyToVRAM(&rangerLinkMan->messageBoxWindow);
        Window_Remove(&rangerLinkMan->messageBoxWindow);
        Window_ClearAndCopyToVRAM(&rangerLinkMan->appNumberStdWindow);
        Window_Remove(&rangerLinkMan->appNumberStdWindow);
    }

    Bg_FreeTilemapBuffer(rangerLinkMan->bgConfig, BG_LAYER_MAIN_0);
    Bg_FreeTilemapBuffer(rangerLinkMan->bgConfig, BG_LAYER_MAIN_1);
    Bg_FreeTilemapBuffer(rangerLinkMan->bgConfig, BG_LAYER_SUB_0);
    Bg_FreeTilemapBuffer(rangerLinkMan->bgConfig, BG_LAYER_SUB_1);
    Heap_Free(rangerLinkMan->bgConfig);
}

BOOL RangerLink_Init(ApplicationManager *appMan, int *unused)
{
    RangerLinkManager *rangerLinkMan = MainMenuUtil_InitAppAndFadeToBlack(appMan, HEAP_ID_RANGER_LINK, sizeof(RangerLinkManager), HEAP_SIZE_RANGER_LINK);

    rangerLinkMan->heapID = HEAP_ID_RANGER_LINK;
    rangerLinkMan->bgConfig = BgConfig_New(rangerLinkMan->heapID);
    rangerLinkMan->saveData = ((ApplicationArgs *)ApplicationManager_Args(appMan))->saveData;
    rangerLinkMan->trainerInfo = SaveData_GetTrainerInfo(rangerLinkMan->saveData);
    rangerLinkMan->pokedex = SaveData_GetPokedex(rangerLinkMan->saveData);
    rangerLinkMan->options = SaveData_GetOptions(rangerLinkMan->saveData);

    MainMenuUtil_Init(rangerLinkMan->heapID);

    rangerLinkMan->mysteryGift = SaveData_GetMysteryGift(rangerLinkMan->saveData);
    rangerLinkMan->unused_14C = 9;
    rangerLinkMan->nextWindowBasetile = WINDOW_CONTENT_TILES_START;
    rangerLinkMan->unused_154 = 0;
    rangerLinkMan->wirelessState = RANGER_COMM_STATE_INIT;
    rangerLinkMan->wirelessActive = FALSE;

    Heap_Create(HEAP_ID_SYSTEM, HEAP_ID_NETWORK_ICON, HEAP_SIZE_NETWORK_ICON);
    Sound_SetSceneAndPlayBGM(SOUND_SCENE_9, SEQ_PRESENT_sseq, 1);

    return TRUE;
}

BOOL RangerLink_Main(ApplicationManager *appMan, int *state)
{
    RangerLinkManager *rangerLinkMan = ApplicationManager_Data(appMan);

    switch (*state) {
    case RANGER_LINK_STATE_INIT:
        InitAndLoadGraphics(rangerLinkMan);

        if (Pokedex_IsObtained(rangerLinkMan->pokedex) == FALSE) {
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_IN, RANGER_LINK_STATE_DEX_REQUIRED_ALERT, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        } else {
            *state = RANGER_LINK_STATE_CHECK_PGT_SPACE;
        }
        break;
    case RANGER_LINK_STATE_DEX_REQUIRED_ALERT:
        if (ShowDexRequiredAlert(rangerLinkMan) == FALSE) {
            MainMenuUtil_SetFadeToWhite(TRUE);
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, RANGER_LINK_STATE_EXIT, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        }
        break;
    case RANGER_LINK_STATE_CHECK_PGT_SPACE:
        ShowWindowsAndDownloadArrow(rangerLinkMan);

        if (MysteryGift_CheckFreePgtSlotExists(rangerLinkMan->mysteryGift) == FALSE) {
            rangerLinkMan->messageBox.renderDelay = 1;
            rangerLinkMan->deliveryManOverloadedPrinterID = MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_DeliveryManOverloaded);
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_IN, RANGER_LINK_STATE_WAIT_EXIT_DELIVERY_MAN_ALERT, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        } else {
            rangerLinkMan->unused_14C = 7;
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_IN, RANGER_LINK_STATE_HANDLE_WIRELESS, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        }
        break;
    case RANGER_LINK_STATE_WAIT_EXIT_DELIVERY_MAN_ALERT:
        if ((Text_IsPrinterActive(rangerLinkMan->deliveryManOverloadedPrinterID) == FALSE) && JOY_NEW(PAD_BUTTON_A)) {
            MainMenuUtil_SetFadeToWhite(TRUE);
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, RANGER_LINK_STATE_EXIT, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        }
        break;
    case RANGER_LINK_STATE_HANDLE_WIRELESS:
        rangerLinkMan->wirelessStatus = DoRangerComm(rangerLinkMan);

        if (rangerLinkMan->wirelessStatus == RANGER_COMM_STATUS_CONNECTION_CANCELED) {
            MainMenuUtil_SetFadeToWhite(TRUE);
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, RANGER_LINK_STATE_EXIT, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        } else if (rangerLinkMan->wirelessStatus == RANGER_COMM_STATUS_TRANSFER_COMPLETED) {
            MainMenuUtil_SetFadeToWhite(TRUE);
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, RANGER_LINK_STATE_EXIT, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        }
        break;
    case RANGER_LINK_STATE_SHOW_WONDERCARD:
        LoadBottomScreenBGGraphics(rangerLinkMan);

        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG0, TRUE);
        GXLayers_EngineBToggleLayers(GX_PLANEMASK_BG1, FALSE);

        WonderCardsApp_ShowWondercard(rangerLinkMan->bgConfig, &rangerLinkMan->manaphyEggWonderCard, HEAP_ID_RANGER_LINK);
        MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_IN, RANGER_LINK_STATE_WAIT_PLAYER_EXIT_WONDERCARD, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        rangerLinkMan->manaphyEggWonderCard.eventHeader.hasWonderCard = FALSE;
        break;
    case RANGER_LINK_STATE_WAIT_PLAYER_EXIT_WONDERCARD:
        if (gSystem.pressedKeys) {
            MainMenuUtil_StartScreenFadeToState(FADE_TYPE_BRIGHTNESS_OUT, RANGER_LINK_STATE_RESET_SYSTEM, state, RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION);
        }
        break;
    case RANGER_LINK_STATE_RESET_SYSTEM:
        OS_ResetSystem(0);
        break;
    case RANGER_LINK_STATE_EXIT:
        FreeApplicationResources(appMan);
        return TRUE;
        break;
    case RANGER_LINK_STATE_WAIT_SCREEN_TRANSITION:
        MainMenuUtil_CheckScreenFadeDone(state);
        break;
    }

    MainMenuUtil_UpdateSprites();

    return FALSE;
}

BOOL RangerLink_Exit(ApplicationManager *appMan, int *unused)
{
    Heap_Destroy(HEAP_ID_NETWORK_ICON);
    EnqueueApplication(FS_OVERLAY_ID(game_opening), &gTitleScreenAppTemplate);
    ApplicationManager_FreeData(appMan);
    Heap_Destroy(HEAP_ID_RANGER_LINK);

    return TRUE;
}

void CreateManaphyEggMysteryGift(RangerLinkManager *param0);

void SetTimeout(RangerLinkManager *param0, int param1);

BOOL CheckCommunicationInterrupted(RangerLinkManager *rangerLinkMan, enum RangerLinkRangerCommState *state, BOOL param2, u32 cancelKey);

enum RangerLinkRangerCommStatus DoRangerComm(RangerLinkManager *rangerLinkMan);

extern const ApplicationManagerTemplate gRangerLinkAppTemplate;
