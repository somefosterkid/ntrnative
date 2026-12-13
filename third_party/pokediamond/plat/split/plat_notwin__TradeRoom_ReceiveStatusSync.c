/* TradeRoom_ReceiveStatusSync: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_02083C44.h"

void TradeRoom_ReceiveStatusSync(int netId, int size, void *data, UnkStruct_TradeRoom_ReceiveStatusSync *context)
{
    context->unk_84->unk_60[netId] = *(u8 *)data;
}
