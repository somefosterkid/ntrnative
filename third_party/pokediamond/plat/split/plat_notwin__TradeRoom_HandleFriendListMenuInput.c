/* TradeRoom_HandleFriendListMenuInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "bg_window.h"
#include "communication_information.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "heap.h"
#include "list_menu.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_list.h"
#include "string_template.h"
#include "trainer_info.h"
#include "wifi_list.h"

int TradeRoom_HandleAbandonRegistrationConfirm(TradeRoom *tradeRoom);
int TradeRoom_HandleDeleteFriendConfirm(TradeRoom *tradeRoom);
void TradeRoom_PrintPalPadMessage(TradeRoom *tradeRoom, int entryId);

int TradeRoom_HandleFriendListMenuInput(TradeRoom *tradeRoom) {
    int input = ListMenu_ProcessInput(tradeRoom->friendListMenu);

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        return 0;
    case MENU_CANCEL: {
        Sound_PlayEffect(SE_CONFIRM_sseq_3);

        TrainerInfo *trainerInfo = CommInfo_TrainerInfo(tradeRoom->registrationTargetNetId);
        StringTemplate_SetPlayerName(tradeRoom->palPadStrTemplate, 0, trainerInfo);
        TradeRoom_PrintPalPadMessage(tradeRoom, 35);
        tradeRoom->subStepCallback = TradeRoom_HandleAbandonRegistrationConfirm;
        break;
    }
    default:
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        tradeRoom->friendToDeleteSlot = input;

        TrainerInfo *trainerInfo = TrainerInfo_New(HEAP_ID_TRADE_ROOM);

        TrainerInfo_SetName(trainerInfo, sub_0202AEF0(tradeRoom->wifiList, input));
        StringTemplate_SetPlayerName(tradeRoom->palPadStrTemplate, 0, trainerInfo);
        Heap_Free(trainerInfo);

        TradeRoom_PrintPalPadMessage(tradeRoom, 36);
        tradeRoom->subStepCallback = TradeRoom_HandleDeleteFriendConfirm;
        break;
    }

    Window_EraseStandardFrame(&tradeRoom->friendListWindow, 0);
    Window_Remove(&tradeRoom->friendListWindow);
    ListMenu_Free(tradeRoom->friendListMenu, NULL, NULL);
    StringList_Free(tradeRoom->friendListChoices);

    return 0;
}
