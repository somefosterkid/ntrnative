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
#include "dpcall/GfGfxLoader_LoadScrnData.h"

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

void FreeApplicationResources(ApplicationManager *appMan);

BOOL RangerLink_Init(ApplicationManager *appMan, int *unused);

BOOL RangerLink_Main(ApplicationManager *appMan, int *state);

BOOL RangerLink_Exit(ApplicationManager *appMan, int *unused);

void CreateManaphyEggMysteryGift(RangerLinkManager *param0);

void SetTimeout(RangerLinkManager *param0, int param1)
{
    param0->timeout = param1;
}

BOOL CheckCommunicationInterrupted(RangerLinkManager *rangerLinkMan, enum RangerLinkRangerCommState *state, BOOL param2, u32 cancelKey)
{
    if (--rangerLinkMan->timeout == 0) {
        ov97_022333BC();
        *state = RANGER_COMM_STATE_CONNECTION_LOST;
        return FALSE;
    }

    if (param2) {
        if (!ov97_02233388()) {
            ov97_022333BC();
            *state = RANGER_COMM_STATE_GOTO_CONNECTION_LOST;
            return FALSE;
        }
    }

    if (cancelKey && JOY_NEW(cancelKey)) {
        ov97_022333BC();
        *state = RANGER_COMM_STATE_CONNECTION_CANCELED;
        return TRUE;
    }

    return FALSE;
}

enum RangerLinkRangerCommStatus DoRangerComm(RangerLinkManager *rangerLinkMan)
{
    enum RangerLinkRangerCommState *state = &rangerLinkMan->wirelessState;

    if (rangerLinkMan->wirelessActive == TRUE) {
        NetworkIcon_SetStrength(WM_LINK_LEVEL_3 - ov97_02233230());

        ov97_022330DC();
        ov97_0223346C(1);
    }

    switch (*state) {
    case RANGER_COMM_STATE_INIT:
        TrainerInfoToRangerStrings(rangerLinkMan);
        WirelessDriver_Init();
        rangerLinkMan->wirelessStarted = TRUE;
        *state = RANGER_COMM_STATE_WAIT_READY;
        break;
    case RANGER_COMM_STATE_WAIT_READY:
        if (WirelessDriver_IsReady()) {
            ov97_02232E38(&WirelessCommInfo, rangerLinkMan->wirelessCommBuffer);
            rangerLinkMan->wirelessActive = TRUE;
            NetworkIcon_Init();
            *state = RANGER_COMM_STATE_2;
        }
        break;
    case RANGER_COMM_STATE_2:
        ov97_02233120();
        SetTimeout(rangerLinkMan, 1600);
        rangerLinkMan->waitDial = Window_AddWaitDial(&rangerLinkMan->messageBoxWindow, BASE_TILE_MESSAGE_BOX_FRAME);
        *state = RANGER_COMM_STATE_3;
        break;
    case RANGER_COMM_STATE_3: {
        int v0 = ov97_02233248();

        if (v0) {
            rangerLinkMan->unk_164 = v0 - 1;
            SetTimeout(rangerLinkMan, 1800);
            *state = RANGER_COMM_STATE_4;
        }

        CheckCommunicationInterrupted(rangerLinkMan, state, FALSE, PAD_BUTTON_B);
    } break;
    case RANGER_COMM_STATE_4:
        if (ov97_0223316C(rangerLinkMan->unk_164)) {
            ov97_022331A8(rangerLinkMan->unk_164);
            *state = RANGER_COMM_STATE_7;
            rangerLinkMan->timeout = 1800;
        }

        CheckCommunicationInterrupted(rangerLinkMan, state, FALSE, PAD_BUTTON_B);
        break;
    case RANGER_COMM_STATE_7:
        CheckCommunicationInterrupted(rangerLinkMan, state, FALSE, PAD_BUTTON_B);

        if (ov97_02233388()) {
            *state = RANGER_COMM_STATE_29;
        }
        break;
    case RANGER_COMM_STATE_29:
        MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_PressAButton);
        Sprite_SetDrawFlag(rangerLinkMan->downloadArrow, FALSE);
        DestroyWaitDial(rangerLinkMan->waitDial);
        rangerLinkMan->waitDial = NULL;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        rangerLinkMan->timeout = 1800;
        *state = RANGER_COMM_STATE_30;
        break;
    case RANGER_COMM_STATE_30:
        if (gSystem.pressedKeys & PAD_BUTTON_A) {
            *state = RANGER_COMM_STATE_8;
        }

        CheckCommunicationInterrupted(rangerLinkMan, state, TRUE, PAD_BUTTON_B);
        break;
    case RANGER_COMM_STATE_8:
        ov97_02233268();
        *state = RANGER_COMM_STATE_9;
        rangerLinkMan->timeout = 1800;
        CheckCommunicationInterrupted(rangerLinkMan, state, TRUE, PAD_BUTTON_B);
        break;
    case RANGER_COMM_STATE_9:
        if (ov97_022332F4()) {
            ov97_0223329C();
            *state = RANGER_COMM_STATE_WAIT_RANGER_RESPONSE;
            rangerLinkMan->timeout = 3200;
            MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_PleaseTouchRangerGameScreen);
            Sound_PlayEffect(SE_CONFIRM_sseq_3);
            rangerLinkMan->waitDial = NULL;

            return RANGER_COMM_STATUS_AWAITING_RANGER;
        }

        CheckCommunicationInterrupted(rangerLinkMan, state, TRUE, PAD_BUTTON_B);
        break;
    case RANGER_COMM_STATE_WAIT_RANGER_RESPONSE:
        if (ov97_022332F4()) {
            MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_AwaitingTransferFromRanger);
            Sprite_SetDrawFlag(rangerLinkMan->downloadArrow, TRUE);
            ShowPlayerCommsDetails(rangerLinkMan);
            *state = RANGER_COMM_STATE_11;
        }

        CheckCommunicationInterrupted(rangerLinkMan, state, TRUE, PAD_BUTTON_B);
        break;
    case RANGER_COMM_STATE_11:
        ov97_022332C8(Unk_ov97_0223E53C, NELEMS(Unk_ov97_0223E53C), 1);
        *state = RANGER_COMM_STATE_12;
        rangerLinkMan->timeout = 3200;
        break;
    case RANGER_COMM_STATE_12:
        if (ov97_02233320()) {
            *state = RANGER_COMM_STATE_13;
            rangerLinkMan->timeout = 60;
            MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_AwaitingTransferFromRanger);
        }

        CheckCommunicationInterrupted(rangerLinkMan, state, TRUE, PAD_BUTTON_B);
        break;
    case RANGER_COMM_STATE_13:
        if (--rangerLinkMan->timeout == 0) {
            MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_ReceivingManaphyEgg);
            rangerLinkMan->waitDial = Window_AddWaitDial(&rangerLinkMan->messageBoxWindow, BASE_TILE_MESSAGE_BOX_FRAME);
            CreateManaphyEggMysteryGift(rangerLinkMan);
            MainMenuUtil_InitSaving(rangerLinkMan->saveData);
            *state = RANGER_COMM_STATE_14;
        }
        break;
    case RANGER_COMM_STATE_14:
        if (MainMenuUtil_SaveState() == SAVE_RESULT_PROCEED_FINAL) {
            *state = RANGER_COMM_STATE_15;
            rangerLinkMan->timeout = 6 + (OS_GetTickLo() % 54);
        }
        break;
    case RANGER_COMM_STATE_15:
        if (--rangerLinkMan->timeout == 0) {
            *state = RANGER_COMM_STATE_16;
        }
        break;
    case RANGER_COMM_STATE_16:
        ov97_022332C8(Unk_ov97_0223E53C, 42, 2);
        *state = RANGER_COMM_STATE_17;
        rangerLinkMan->timeout = 1200;
        break;
    case RANGER_COMM_STATE_17:
        if (ov97_0223334C()) {
            MainMenuUtil_ContinueSaving();

            *state = RANGER_COMM_STATE_18;
            rangerLinkMan->timeout = 800;
            break;
        }

        if (--rangerLinkMan->timeout == 0) {
            ov97_022333BC();
            *state = RANGER_COMM_STATE_CONNECTION_LOST;
            rangerLinkMan->timeout = 120;
        }

        if (!ov97_02233388()) {
            ov97_022333BC();
            *state = RANGER_COMM_STATE_GOTO_CONNECTION_LOST;
            rangerLinkMan->timeout = 120;
        }
        break;
    case RANGER_COMM_STATE_18:
        if (MainMenuUtil_GetSavingStatus() == MAIN_MENU_UTIL_SAVE_FAILURE) {
            ov97_022333BC();
            *state = RANGER_COMM_STATE_GOTO_CONNECTION_LOST;
            rangerLinkMan->timeout = 120;
        } else if (MainMenuUtil_GetSavingStatus() != MAIN_MENU_UTIL_SAVE_SUCCESS) {
            MainMenuUtil_SaveState();
        } else {
            if (ov97_02233320() || (!ov97_02233388())) {
                *state = RANGER_COMM_STATE_TRANSFER_COMPLETED;
                rangerLinkMan->timeout = 1;
                ov97_022333BC();
                break;
            }
        }

        if (--rangerLinkMan->timeout == 0) {
            ov97_022333BC();
            *state = RANGER_COMM_STATE_CONNECTION_LOST;
            rangerLinkMan->timeout = 10;
        }
        // Fallthrough
    case RANGER_COMM_STATE_TRANSFER_COMPLETED:
        if (--rangerLinkMan->timeout == 0) {
            *state = RANGER_COMM_STATE_WAIT_TRANSFER_COMPLETED;

            MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_TransferCompleted);

            Sprite_SetDrawFlag(rangerLinkMan->downloadArrow, FALSE);
            DestroyWaitDial(rangerLinkMan->waitDial);
            Sound_PlayEffect(SE_CONFIRM_sseq_3);

            rangerLinkMan->waitDial = NULL;
        }
        break;
    case RANGER_COMM_STATE_WAIT_TRANSFER_COMPLETED:
        if (ov97_022333FC()) {
            if (rangerLinkMan->wirelessStarted == TRUE) {
                WirelessDriver_Shutdown();
                NetworkIcon_Destroy();
                rangerLinkMan->wirelessStarted = FALSE;
            }

            if (gSystem.pressedKeys & PAD_BUTTON_A) {
                *state = RANGER_COMM_STATE_DONE;
                return RANGER_COMM_STATUS_TRANSFER_COMPLETED;
            }
        }
        break;
    case RANGER_COMM_STATE_GOTO_CONNECTION_LOST:
        *state = RANGER_COMM_STATE_CONNECTION_LOST;
    case RANGER_COMM_STATE_CONNECTION_LOST:
        MainMenuUtil_ShowWindowAtPos(rangerLinkMan->bgConfig, &rangerLinkMan->messageBox, 2, 19, MysteryGiftMenu_Text_ConnectionWithRangerLost);
        Sprite_SetDrawFlag(rangerLinkMan->downloadArrow, FALSE);

        if (rangerLinkMan->waitDial) {
            DestroyWaitDial(rangerLinkMan->waitDial);
        }

        rangerLinkMan->waitDial = NULL;
        *state = RANGER_COMM_STATE_SHUTDOWN_WIRELESS_AND_REBOOT;
        break;
    case RANGER_COMM_STATE_SHUTDOWN_WIRELESS_AND_REBOOT:
        if (ov97_022333FC()) {
            if (rangerLinkMan->wirelessStarted == TRUE) {
                WirelessDriver_Shutdown();
                NetworkIcon_Destroy();
                rangerLinkMan->wirelessStarted = FALSE;
            }

            if (gSystem.pressedKeys & PAD_BUTTON_A) {
                OS_ResetSystem(0);
            }
        }
        break;
    case RANGER_COMM_STATE_CONNECTION_CANCELED:
        if (ov97_022333FC()) {
            if (rangerLinkMan->wirelessStarted == TRUE) {
                WirelessDriver_Shutdown();
                NetworkIcon_Destroy();
                rangerLinkMan->wirelessStarted = FALSE;

                if (rangerLinkMan->waitDial) {
                    DestroyWaitDial(rangerLinkMan->waitDial);
                }

                return RANGER_COMM_STATUS_CONNECTION_CANCELED;
            }
        }
        break;
    case RANGER_COMM_STATE_DONE:
        break;
    default:
        break;
    }

    return RANGER_COMM_STATUS_CONTINUE;
}

extern const ApplicationManagerTemplate gRangerLinkAppTemplate;
