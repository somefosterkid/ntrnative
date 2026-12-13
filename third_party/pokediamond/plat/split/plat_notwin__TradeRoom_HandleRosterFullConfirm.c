/* TradeRoom_HandleRosterFullConfirm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "communication_information.h"
#include "constants/menu.h"
#include "string_template.h"
#include "trainer_info.h"

int TradeRoom_HandleAbandonRegistrationConfirm(TradeRoom *tradeRoom);
int TradeRoom_BuildFriendListMenu(TradeRoom *tradeRoom);

int TradeRoom_HandleRosterFullConfirm(TradeRoom *tradeRoom)
{
    switch (TradeRoom_ProcessYesNoChoice(tradeRoom->bgConfig, &tradeRoom->yesNoMenu, &tradeRoom->yesNoMenuStep)) {
    case MENU_YES:
        tradeRoom->subStepCallback = TradeRoom_BuildFriendListMenu;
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
