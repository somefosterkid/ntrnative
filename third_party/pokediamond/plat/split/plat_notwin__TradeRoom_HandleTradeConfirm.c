/* TradeRoom_HandleTradeConfirm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/application.h"
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "bg_window.h"
#include "constants/menu.h"
#include "font.h"

int TradeRoom_HandleMutualTradeConfirmSync(TradeRoom *tradeRoom);
BOOL TradeRoom_HasUsablePartyAfterTrade(TradeRoom *tradeRoom);
int TradeRoom_WarnBallCapsuleDetach(TradeRoom *tradeRoom);

int TradeRoom_HandleTradeConfirm(TradeRoom *tradeRoom) {
    switch (TradeRoom_ProcessYesNoChoice(tradeRoom->bgConfig, &tradeRoom->yesNoMenu, &tradeRoom->yesNoMenuStep)) {
    case MENU_YES:
        if (tradeRoom->monDisplayData[tradeRoom->selectedSlot[0]].ballCapsuleId == 0) {
            if (TradeRoom_HasUsablePartyAfterTrade(tradeRoom)) {
                Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
                TradeRoom_PrintMessage(&tradeRoom->windows[23], 20, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
                tradeRoom->subStepCallback = TradeRoom_HandleMutualTradeConfirmSync;
                TradeRoom_SyncValueToPartner(tradeRoom, TRADE_CMD_SYNC_STATUS, 3);
                tradeRoom->didConfirmTrade = TRUE;
            } else {
                tradeRoom->subStepCallback = TradeRoom_HandleMutualTradeConfirmSync;
                TradeRoom_SyncValueToPartner(tradeRoom, TRADE_CMD_SYNC_STATUS, 4);
            }
        } else {
            tradeRoom->subStepCallback = TradeRoom_WarnBallCapsuleDetach;
        }
        break;
    case MENU_CANCEL:
        Bg_FillTilemapRect(tradeRoom->bgConfig, 0, 0, 0, 0, 32, 24, 0);
        TradeRoom_PrintMessage(&tradeRoom->windows[23], 20, FONT_MESSAGE, tradeRoom->msgLoader, tradeRoom->strTemplate);
        tradeRoom->subStepCallback = TradeRoom_HandleMutualTradeConfirmSync;
        TradeRoom_SyncValueToPartner(tradeRoom, TRADE_CMD_SYNC_STATUS, 4);
        break;
    default:
        break;
    }

    return 0;
}
