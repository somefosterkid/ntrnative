/* TradeRoom_GetHugeTransferBuffer: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */

#include "../notwin/sub_02083D30_s.h"

void *TradeRoom_GetHugeTransferBuffer(s32 arg0, UnkStruct_TradeRoom_GetHugeTransferBuffer *arg1) {
    return arg1->unk_84 + 0x22F4 + (0x590 * arg0);
}
