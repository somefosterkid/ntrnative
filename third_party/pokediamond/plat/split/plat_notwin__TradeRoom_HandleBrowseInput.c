/* TradeRoom_HandleBrowseInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "constants/pokemon.h"
#include "nitro/pad/common/pad.h"
#include "system.h"

int TradeRoom_PromptQuitConfirm(TradeRoom *tradeRoom);
int TradeRoom_ShowMonActionMenu(TradeRoom *tradeRoom);
int TradeRoom_ShowPartnerMonActionMenu(TradeRoom *tradeRoom);

int TradeRoom_HandleBrowseInput(TradeRoom *tradeRoom)
{
    TradeRoom_PollDPadDirection(&tradeRoom->pendingDirection[0]);

    if (JOY_NEW(PAD_BUTTON_A)) {
        if (tradeRoom->pendingDirection[0] == 0) {
            if (tradeRoom->selectedSlot[0] == 12) {
                tradeRoom->subStepCallback = TradeRoom_PromptQuitConfirm;
            } else if (tradeRoom->selectedSlot[0] < MAX_PARTY_SIZE) {
                tradeRoom->subStepCallback = TradeRoom_ShowMonActionMenu;
            } else if ((tradeRoom->selectedSlot[0] >= MAX_PARTY_SIZE) && (tradeRoom->selectedSlot[0] < 12)) {
                tradeRoom->subStepCallback = TradeRoom_ShowPartnerMonActionMenu;
            }
        }
    }

    return 0;
}
