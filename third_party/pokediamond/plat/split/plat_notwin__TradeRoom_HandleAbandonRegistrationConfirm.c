/* TradeRoom_HandleAbandonRegistrationConfirm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "constants/menu.h"

int TradeRoom_ProcessPendingFriendRegistration(TradeRoom *tradeRoom);
int TradeRoom_HandleRosterFullConfirm(TradeRoom *tradeRoom);

int TradeRoom_HandleAbandonRegistrationConfirm(TradeRoom *tradeRoom)
{
    switch (TradeRoom_ProcessYesNoChoice(tradeRoom->bgConfig, &tradeRoom->yesNoMenu, &tradeRoom->yesNoMenuStep)) {
    case MENU_YES:
        tradeRoom->subStepCallback = TradeRoom_ProcessPendingFriendRegistration;
        break;
    case MENU_CANCEL:
        TradeRoom_PrintPalPadMessage(tradeRoom, 0x22);
        tradeRoom->subStepCallback = TradeRoom_HandleRosterFullConfirm;
        break;
    default:
        break;
    }

    return 0;
}
