/* TradeRoom_CheckForFriendRegistration: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "constants/heap.h"
#include "font.h"
#include "message.h"
#include "string_template.h"
#include "unk_020363E8.h"
#include "unk_0203909C.h"
#include "wifi_list.h"

int TradeRoom_WaitForCancelSync(TradeRoom *tradeRoom);
int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);

int TradeRoom_CheckForFriendRegistration(TradeRoom *tradeRoom)
{
    if (0 == sub_020391DC(tradeRoom->saveData, tradeRoom->pendingRegistrationFlags, HEAP_ID_TRADE_ROOM)) {
        CommTiming_StartSync(19);
        TradeRoom_PrintMessage(&tradeRoom->windows[23], 28, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
        tradeRoom->subStepCallback = TradeRoom_WaitForCancelSync;
        return 0;
    }

    tradeRoom->palPadStrTemplate = StringTemplate_Default(HEAP_ID_TRADE_ROOM);
    tradeRoom->palPadMsgLoader = MessageLoader_Init(0, 26, 593, HEAP_ID_TRADE_ROOM);
    tradeRoom->wifiList = SaveData_GetWiFiList(tradeRoom->saveData);
    tradeRoom->subStepCallback = TradeRoom_ProcessPendingFriendRegistration;

    return 0;
}
