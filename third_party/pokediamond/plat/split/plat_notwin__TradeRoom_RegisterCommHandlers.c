/* TradeRoom_RegisterCommHandlers: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/comm_cmd_table.h"
#include "unk_02032798.h"

#include "unk_02032798.h"
extern const CommCmdTable sTradeRoomCommHandlers[];

void TradeRoom_RegisterCommHandlers(void *context)
{
    CommCmd_Init(sTradeRoomCommHandlers, 11, context);
}
