/* TradeRoom_ProcessPendingFriendRegistration: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "bag.h"
#include "communication_information.h"
#include "communication_system.h"
#include "constants/heap.h"
#include "font.h"
#include "generated/items.h"
#include "message.h"
#include "string_template.h"
#include "struct_defs/wi_fi_list.h"
#include "trainer_info.h"
#include "unk_020363E8.h"
#include "unk_0203909C.h"
#include "wifi_list.h"

int TradeRoom_HandleRegisterFriendConfirm(TradeRoom *tradeRoom);
void TradeRoom_PrintPalPadMessage(TradeRoom *tradeRoom, int entryId);
int TradeRoom_WaitForCancelSync(TradeRoom *tradeRoom);

int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom) {
    tradeRoom->registrationTargetNetId = -1;

    for (int i = 0; i < CommSys_ConnectedCount(); i++) {
        if (tradeRoom->pendingRegistrationFlags[i] == 2) {
            tradeRoom->registrationTargetNetId = i;
            tradeRoom->pendingRegistrationFlags[i] = 0;
            break;
        }
    }

    if (tradeRoom->registrationTargetNetId == -1) {
        MessageLoader_Free(tradeRoom->palPadMsgLoader);
        StringTemplate_Free(tradeRoom->palPadStrTemplate);
        CommTiming_StartSync(19);
        TradeRoom_PrintMessage(&tradeRoom->windows[23], 28, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
        tradeRoom->subStepCallback = TradeRoom_WaitForCancelSync;
        return 0;
    }

    if (Bag_CanRemoveItem(SaveData_GetBag(tradeRoom->saveData), ITEM_PAL_PAD, 1, HEAP_ID_TRADE_ROOM) == TRUE) {
        TrainerInfo *trainerInfo = CommInfo_TrainerInfo(tradeRoom->registrationTargetNetId);
        StringTemplate_SetPlayerName(tradeRoom->palPadStrTemplate, 0, trainerInfo);
        TradeRoom_PrintPalPadMessage(tradeRoom, 33);
        tradeRoom->subStepCallback = TradeRoom_HandleRegisterFriendConfirm;
        return 0;
    }

    WiFiList *wifiList = SaveData_GetWiFiList(tradeRoom->saveData);

    for (int i = 0; i < MAX_FRIENDS; i++) {
        if (!WiFiList_IsValidFriendData(wifiList, i)) {
            sub_02039298(tradeRoom->saveData, tradeRoom->registrationTargetNetId, i, HEAP_ID_TRADE_ROOM, 0);
            break;
        }
    }

    tradeRoom->subStepCallback = TradeRoom_ProcessPendingFriendRegistration;
    return 0;
}
