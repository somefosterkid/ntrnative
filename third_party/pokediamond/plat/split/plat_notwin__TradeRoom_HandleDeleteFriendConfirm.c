/* TradeRoom_HandleDeleteFriendConfirm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "communication_information.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "string_template.h"
#include "trainer_info.h"
#include "unk_0203909C.h"

int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);
int TradeRoom_HandleAbandonRegistrationConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleDeleteFriendConfirm(TradeRoom *tradeRoom)
{
    switch (TradeRoom_ProcessYesNoChoice(tradeRoom->bgConfig, &tradeRoom->yesNoMenu, &tradeRoom->yesNoMenuStep)) {
    case MENU_YES:
        sub_02028468(tradeRoom->wifiList, tradeRoom->friendToDeleteSlot);
        sub_02039298(tradeRoom->saveData, tradeRoom->registrationTargetNetId, 32 - 1, HEAP_ID_TRADE_ROOM, 0);
        tradeRoom->subStepCallback = TradeRoom_ProcessPendingFriendRegistration;
        break;
    case MENU_CANCEL: {
        TrainerInfo *trainerInfo = CommInfo_TrainerInfo(tradeRoom->registrationTargetNetId);
        StringTemplate_SetPlayerName(tradeRoom->palPadStrTemplate, 0, trainerInfo);
        TradeRoom_PrintPalPadMessage(tradeRoom, 35);
        tradeRoom->subStepCallback = TradeRoom_HandleAbandonRegistrationConfirm;
        break;
    }
    default:
        break;
    }

    return 0;
}
