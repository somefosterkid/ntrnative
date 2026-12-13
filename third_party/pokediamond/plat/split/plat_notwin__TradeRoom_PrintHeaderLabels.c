/* TradeRoom_PrintHeaderLabels: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "applications/trade_room/helpers.h"
#include "communication_information.h"
#include "communication_system.h"
#include "message.h"
#include "string_gf.h"
#include "trainer_info.h"

void TradeRoom_PrintHeaderLabels(TradeRoom *tradeRoom)
{
    TrainerInfo *ownTrainerInfo = CommInfo_TrainerInfo(CommSys_CurNetId());
    TrainerInfo *partnerTrainerInfo = CommInfo_TrainerInfo(CommSys_CurNetId() ^ 1);
    String *ownName = TrainerInfo_NameNewString(ownTrainerInfo, 26);
    String *partnerName = TrainerInfo_NameNewString(partnerTrainerInfo, 26);
    String *quitMsg = MessageLoader_GetNewString(tradeRoom->msgLoader, 48);

    TradeRoom_PrintStringInWindow(&tradeRoom->windows[0], ownName, 10, 0, 1, 1);
    TradeRoom_PrintStringInWindow(&tradeRoom->windows[1], partnerName, 10, 0, 1, 1);
    TradeRoom_PrintStringInWindow(&tradeRoom->windows[6], quitMsg, 5, 0, 1, 1);

    String_Free(quitMsg);
    String_Free(partnerName);
    String_Free(ownName);
}
