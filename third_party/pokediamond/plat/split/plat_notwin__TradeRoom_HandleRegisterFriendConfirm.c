/* TradeRoom_HandleRegisterFriendConfirm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "unk_0203909C.h"
#include "wifi_list.h"

int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);
int TradeRoom_HandleRosterFullConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleRegisterFriendConfirm(TradeRoom *tradeRoom)
{
    switch (TradeRoom_ProcessYesNoChoice(tradeRoom->bgConfig, &tradeRoom->yesNoMenu, &tradeRoom->yesNoMenuStep)) {
    case MENU_YES: {
        int i;
        tradeRoom->subStepCallback = TradeRoom_ProcessPendingFriendRegistration;

        for (i = 0; i < 32; i++) {
            if (!WiFiList_IsValidFriendData(tradeRoom->wifiList, i)) {
                sub_02039298(tradeRoom->saveData, tradeRoom->registrationTargetNetId, i, HEAP_ID_TRADE_ROOM, 0);
                break;
            }
        }

        if (i == 32) {
            TradeRoom_PrintPalPadMessage(tradeRoom, 34);
            tradeRoom->subStepCallback = TradeRoom_HandleRosterFullConfirm;
            return 0;
        }

        break;
    }
    case MENU_CANCEL:
        tradeRoom->subStepCallback = TradeRoom_ProcessPendingFriendRegistration;
        break;
    default:
        break;
    }

    return 0;
}
