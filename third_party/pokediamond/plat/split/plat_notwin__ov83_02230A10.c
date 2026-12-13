/* ov83_02230A10: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "comm_manager.h"
#include "communication_system.h"
#include "gx_layers.h"
#include "main_menu/distribution_cartridge.h"
#include "main_menu/main_menu_util.h"
#include "main_menu/mystery_gift_app.h"
#include "main_menu/ov97_02232054.h"
#include "main_menu/wonder_cards_app.h"
#include "mystery_gift.h"
#include "network_icon.h"
#include "nitro/ctrdg/common/ctrdg_common.h"
#include "overlay_manager.h"
#include "sound_playback.h"
#include "system.h"
#include "unk_020363E8.h"

#include "../notwin/ov83_02230954.h"

extern UnkStruct_ov83_02230A10 ov83_0223B888;
void *OverlayManager_GetData(ApplicationManager *appMan);
void ov83_022313E4(MysteryGiftAppData *appData);
int ShowAppMainMenu(ApplicationManager *appMan, MysteryGiftAppData *appData);
void LoadDownloadArrowSpriteResources(MysteryGiftAppData *appData);
void ov83_02230604(ApplicationManager *appMan, enum MysteryGiftAppState *state, int (*onCancel)(ApplicationManager *));
int ExitToTitleScreen(ApplicationManager *appMan);
int ReturnToMysteryGiftMenu(ApplicationManager *appMan);
int ReturnToReceptionMethodChoiceAfterRefusingWireless(ApplicationManager *appMan);
int ReturnToReceptionMethodChoiceAfterRefusingGift(ApplicationManager *appMan);
int DisconnectLocalWireless(ApplicationManager *appMan);
void ToggleWaitDial(MysteryGiftAppData *appData, BOOL show);
void ShowWonderCardTitle(ApplicationManager *appMan, Window *window, void *title);
void ShowMessageBox(ApplicationManager *appMan, Window *window, u32 entryId);
void ov83_0222FD84(ApplicationManager *appMan, BOOL hideMsgBox);
void ov83_0222FF80(ApplicationManager *appMan);
void ov83_0222FCE4(ApplicationManager *appMan);
void ov83_0222FA4C(ApplicationManager *appMan);
void ov83_0222FB44(Window *window, u8 skipTransfer);
void SetDownloadArrowAnim(MysteryGiftAppData *appData, int animID);
WonderCard *GetReceivedWonderCard(ApplicationManager *appMan);
int ShowMessageBoxIntoStateTransition(ApplicationManager *appMan, Window *window, int textEntryId, int nextState);
int ShowMessageBoxForCanReceiveStatus(ApplicationManager *appMan);
void ShowMysteryGiftMenuOptions(ApplicationManager *appMan, int windowBaseTile, u32 textEntryId);
void SearchForWiFiDistributionEvent(ApplicationManager *appMan, enum MysteryGiftAppState *state);
void FreeMultiplayerCommResources(MysteryGiftAppData *appData);
void LoadBottomScreenBg(BgConfig *bgConfig);
void UpdateLocalWirelessDistributionState(MysteryGiftAppData *appData);
void ov83_02231494(void);

int ov83_02230A10(ApplicationManager *appMan, enum MysteryGiftAppState *state)
{
    MysteryGiftAppData *appData = OverlayManager_GetData(appMan);
    int netID;

    CTRDG_IsExisting();

    if (appData->unk_62C != 29) {
        ov83_022313E4(appData);
    }

    switch (*state) {
    case 0:
        MainMenuUtil_Init(0x56);
        appData->statePtr = state;
        *state = 1;
        break;
    case 1:
        ShowAppMainMenu(appMan, appData);
        LoadDownloadArrowSpriteResources(appData);
        MainMenuUtil_StartScreenFadeToState(1, 3, (int *)state, 2);
        break;
    case 2:
        MainMenuUtil_CheckScreenFadeDone((int *)state);
        break;
    case 3:
        ov83_02230604(appMan, state, ExitToTitleScreen);
        break;
    case 4:
        ov83_02230604(appMan, state, ReturnToMysteryGiftMenu);
        break;
    case 5:
        ov83_02230604(appMan, state, ReturnToReceptionMethodChoiceAfterRefusingWireless);
        break;
    case 27:
        SearchForWiFiDistributionEvent(appMan, state);
        break;
    case 32:
        UpdateLocalWirelessDistributionState(appData);

        if (ov83_0223B888.unk_10 == 0x2C) {
            ToggleWaitDial(appData, 0);
            GetReceivedWonderCard(appMan);
            appData->canReceiveGiftStatus = ov97_02232148(appData->saveData, &appData->eventData);

            if (appData->canReceiveGiftStatus == 1) {
                ToggleWaitDial(appData, 0);
                *state = 0x30;
            } else {
                if (!WindowIsInUse(&appData->wonderCardTitleWindow)) {
                    Window_Add(appData->bgConfig, &appData->wonderCardTitleWindow, 0, 3, 2, 26, 4, 0, 0x1C4);
                }

                ShowWonderCardTitle(appMan, &appData->wonderCardTitleWindow, ov83_02239DA0());
                ShowMessageBox(appMan, &appData->messageBox, 4);
                ov83_0222FF80(appMan);
                *state = 0x1F;
            }
        }

        if (ov83_0223B888.unk_10 == 0x2D || ov83_0223B888.unk_10 == 0x2E) {
            ov83_02231494();
            *state = 0x11;
        }
        break;
    case 31:
        ov83_02230604(appMan, state, DisconnectLocalWireless);
        UpdateLocalWirelessDistributionState(appData);
        break;
    case 33:
        MainMenuUtil_LoadGiftSprite(appData->bgConfig, GetReceivedWonderCard(appMan));
        ToggleWaitDial(appData, 1);
        ov83_0222FCE4(appMan);
        *state = 0x22;
        break;
    case 34:
        if (MainMenuUtil_GetSavingStatus() == 4) {
            MainMenuUtil_ContinueSaving();
        }

        if (MainMenuUtil_GetSavingStatus() == 2) {
            ToggleWaitDial(appData, 0);
            SetDownloadArrowAnim(appData, -1);
            Sound_PlayEffect(0x624);
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 8, 0x36);
        } else if (MainMenuUtil_GetSavingStatus() == 3) {
            SetDownloadArrowAnim(appData, -1);
            appData->eventData.header.hasWonderCard = 0;
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 0x1A, 0x36);
        }
        break;
    case 35:
        UpdateLocalWirelessDistributionState(appData);

        if (ov83_0223B888.unk_10 == 0x2C || ov83_0223B888.unk_10 == 0x2D || ov83_0223B888.unk_10 == 0x2E) {
            if (ov83_0223B888.unk_10 == 0x2E) {
                ov83_02231494();
            }

            *state = ReturnToReceptionMethodChoiceAfterRefusingGift(appMan);
        }
        break;
    case 7:
        appData->unk_438 = ov83_0222F950(appData);

        if (appData->unk_438 != -1) {
            ToggleWaitDial(appData, 0);
            appData->canReceiveGiftStatus = ov97_02232148(appData->saveData, &appData->eventData);

            if (!WindowIsInUse(&appData->wonderCardTitleWindow)) {
                Window_Add(appData->bgConfig, &appData->wonderCardTitleWindow, 0, 3, 2, 26, 4, 0, 0x1C4);
            }

            ShowWonderCardTitle(appMan, &appData->wonderCardTitleWindow, appData->eventData.header.title);
            ShowMessageBox(appMan, &appData->messageBox, 4);
            ov83_0222FD84(appMan, 0);
            *state = 8;
        }

        if (gSystem.pressedKeys & 2 || --appData->wirelessCommsTimeout == 0) {
            ToggleWaitDial(appData, 0);
            ov83_0222F9DC();
            NetworkIcon_Destroy();
            *state = 0x11;
        }
        break;
    case 8:
        ov83_02230604(appMan, state, ReturnToReceptionMethodChoiceAfterRefusingGift);
        break;
    case 9:
        netID = CommSys_CurNetId();

        if (netID != 0 && CommSys_IsPlayerConnected(netID)) {
            if (CommTiming_IsSyncState(0xAB) == 1) {
                ToggleWaitDial(appData, 0);
                CommManager_SetErrorHandling(1, 1);
                ShowMessageBox(appMan, &appData->messageBox, 7);
                SetDownloadArrowAnim(appData, 1);
                ToggleWaitDial(appData, 1);
                appData->wirelessCommsTimeout = 600;
                *state = 10;
            }
        } else if (netID != 0 && CommSys_IsPlayerConnected(netID) == 0) {
            ov83_0222F9DC();
            NetworkIcon_Destroy();
            SetDownloadArrowAnim(appData, -1);
            ToggleWaitDial(appData, 0);
            *state = 0x10;
            break;
        }

        if (gSystem.pressedKeys & 2 || --appData->wirelessCommsTimeout == 0) {
            ov83_0222F9DC();
            NetworkIcon_Destroy();
            SetDownloadArrowAnim(appData, -1);
            ToggleWaitDial(appData, 0);
            *state = 0x11;
        }
        break;
    case 10:
        if (ov83_0222F9A0()) {
            *state = 0xB;
        }

        netID = CommSys_CurNetId();

        if (gSystem.pressedKeys & 2 || --appData->wirelessCommsTimeout == 0 || (netID != 0 && CommSys_IsPlayerConnected(netID) == 0)) {
            ToggleWaitDial(appData, 0);
            ov83_0222F9DC();
            NetworkIcon_Destroy();
            *state = 0x11;
        }
        break;
    case 11:
        MainMenuUtil_LoadGiftSprite(appData->bgConfig, GetReceivedWonderCard(appMan));
        CommManager_SetErrorHandling(0, 0);
        ov83_0222FCE4(appMan);
        *state = 0xC;
        break;
    case 12:
        netID = CommSys_CurNetId();

        if (netID != 0 && CommSys_IsPlayerConnected(netID) == 0) {
            ov83_0222F9DC();
            appData->cancelSave = 1;
            MainMenuUtil_CancelSave();
            ToggleWaitDial(appData, 0);
            NetworkIcon_Destroy();
            SetDownloadArrowAnim(appData, -1);
            *state = 0xE;
            break;
        }

        if (MainMenuUtil_GetSavingStatus() == 4) {
            CommTiming_StartSync(0x93);
            *state = 0xD;
            appData->delay = 0x78;
        } else if (MainMenuUtil_GetSavingStatus() == 3) {
            MainMenuUtil_CancelSave();
            appData->eventData.header.hasWonderCard = 0;
            ToggleWaitDial(appData, 0);
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 0x1A, 0x36);
        }
        break;
    case 13:
        if (CommTiming_IsSyncState(0x93) == 1) {
            MainMenuUtil_ContinueSaving();
            appData->delay = 10;
            *state = 0xF;
        } else if (--appData->delay == 0) {
            MainMenuUtil_CancelSave();
            appData->eventData.header.hasWonderCard = 0;
            ToggleWaitDial(appData, 0);
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 0x1A, 0x36);
        }
        break;
    case 14:
        ov83_0222FB44(&appData->wonderCardTitleWindow, 0);
        appData->eventData.header.hasWonderCard = 0;
        *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 0x1C, 0x36);
        break;
    case 15:
        if (--appData->delay == 0) {
            ToggleWaitDial(appData, 0);
            ov83_0222F9DC();
            NetworkIcon_Destroy();
            Sound_PlayEffect(0x624);
            SetDownloadArrowAnim(appData, -1);
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 8, 0x36);
        }
        break;
    case 16:
        Sound_PlayEffect(0x5DC);
        ShowMessageBox(appMan, &appData->messageBox, 0x18);
        ov83_0222FB44(&appData->wonderCardTitleWindow, 0);
        *state = 0x12;
        break;
    case 17:
        ToggleWaitDial(appData, 0);
        Sound_PlayEffect(0x5DC);
        ShowMessageBox(appMan, &appData->messageBox, 0x17);
        ov83_0222FB44(&appData->wonderCardTitleWindow, 0);
        *state = 0x12;
        break;
    case 18:
        if (gSystem.pressedKeys != 0) {
            Sound_PlayEffect(0x5DC);
            ShowMysteryGiftMenuOptions(appMan, 0xC4, 0);
            *state = 3;
        }
        break;
    case 19:
        if (appData->foundGiftType != 0x1B) {
            DistributionCartridge_ReadData(&appData->eventData, 0x3A8);
        }

        appData->canReceiveGiftStatus = ov97_02232148(appData->saveData, &appData->eventData);

        if (appData->canReceiveGiftStatus == 1) {
            ToggleWaitDial(appData, 0);
            *state = 0x30;
        } else {
            if (!WindowIsInUse(&appData->wonderCardTitleWindow)) {
                Window_Add(appData->bgConfig, &appData->wonderCardTitleWindow, 0, 3, 2, 26, 4, 0, 0x1C4);
            }

            ShowWonderCardTitle(appMan, &appData->wonderCardTitleWindow, appData->eventData.header.title);
            ShowMessageBox(appMan, &appData->messageBox, 4);
            ov83_0222FD84(appMan, 0);
            *state = 0x14;
        }
        break;
    case 20:
        ov83_02230604(appMan, state, ReturnToReceptionMethodChoiceAfterRefusingGift);
        break;
    case 21:
        *state = 0x16;
        break;
    case 22:
        MainMenuUtil_LoadGiftSprite(appData->bgConfig, GetReceivedWonderCard(appMan));
        ShowMessageBox(appMan, &appData->messageBox, 7);
        SetDownloadArrowAnim(appData, 1);
        ToggleWaitDial(appData, 1);
        appData->delay = 0x3C;
        *state = 0x17;
        break;
    case 23:
        if (--appData->delay == 0) {
            ov83_0222FCE4(appMan);
            *state = 0x18;
        }
        break;
    case 24:
        if (MainMenuUtil_GetSavingStatus() == 4) {
            MainMenuUtil_ContinueSaving();
        }

        if (MainMenuUtil_GetSavingStatus() == 2) {
            appData->delay = 1;
            ToggleWaitDial(appData, 0);
            SetDownloadArrowAnim(appData, -1);
            Sound_PlayEffect(0x624);
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 8, 0x19);
        } else if (MainMenuUtil_GetSavingStatus() == 3) {
            SetDownloadArrowAnim(appData, -1);
            appData->eventData.header.hasWonderCard = 0;
            *state = ShowMessageBoxIntoStateTransition(appMan, &appData->messageBox, 0x1A, 0x36);
        }
        break;
    case 25:
        if (--appData->delay == 0) {
            appData->delay = 0x10000;
            *state = 0x36;
        }
        break;
    case 48:
        if (appData->canReceiveGiftStatus != 5) {
            FreeMultiplayerCommResources(appData);
        }

        *state = ShowMessageBoxForCanReceiveStatus(appMan);
        ov83_0222FB44(&appData->menuWindows[2], 0);
        break;
    case 49:
        *state = ShowMessageBoxIntoStateTransition(appMan, NULL, 0, *state);
        break;
    case 50:
        if (gSystem.pressedKeys != 0) {
            ov83_0222FB44(&appData->wonderCardTitleWindow, 0);
            *state = ReturnToMysteryGiftMenu(appMan);
        }
        break;
    case 51:
        ov83_0222FD84(appMan, 1);
        *state = 8;
        appData->canReceiveGiftStatus = 0;
        break;
    case 52:
        ov83_0222FA4C(appMan);
        appData->exitToWondercardsApp = 0;
        return 1;
    case 53:
        ov83_0222FA4C(appMan);
        appData->exitToWondercardsApp = 1;
        return 1;
    case 54:
        if (gSystem.pressedKeys != 0) {
            Sound_PlayEffect(0x5DC);

            if (appData->eventData.header.hasWonderCard == 1) {
                MainMenuUtil_StartScreenFadeToState(0, 0x37, (int *)appData->statePtr, 2);
            } else {
                MainMenuUtil_SetFadeToWhite(1);
                MainMenuUtil_StartScreenFadeToState(0, 0x38, (int *)appData->statePtr, 2);
            }
        }
        break;
    case 55:
        LoadBottomScreenBg(appData->bgConfig);
        GXLayers_EngineBToggleLayers(1, 0);
        GXLayers_EngineBToggleLayers(2, 1);
        WonderCardsApp_ShowWondercard(appData->bgConfig, &appData->eventData.wonderCard, 0x56);
        MainMenuUtil_StartScreenFadeToState(1, 0x36, (int *)appData->statePtr, 2);
        appData->eventData.header.hasWonderCard = 0;
        break;
    case 56:
        OS_ResetSystem(0);
        break;
    }

    if (appData->mainCallback != NULL) {
        appData->mainCallback(appData);
    }

    MainMenuUtil_UpdateSprites();
    return 0;
}
