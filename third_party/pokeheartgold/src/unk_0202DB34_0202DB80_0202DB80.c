#include "global.h"

#include "global_trade.h"

u32 sub_0202DB80(GlobalTrade *globalTrade);

u32 sub_0202DB80(GlobalTrade *globalTrade) {
    return globalTrade->depositTradeDatestamp;
}

void sub_0202DB88(GlobalTrade *globalTrade, u32 datestamp);

void sub_0202DB88(GlobalTrade *globalTrade, u32 datestamp) {
    globalTrade->depositTradeDatestamp = datestamp;
}

u32 sub_0202DB90(GlobalTrade *globalTrade);

u32 sub_0202DB90(GlobalTrade *globalTrade) {
    return globalTrade->searchTradeDatestamp;
}

void sub_0202DB98(GlobalTrade *globalTrade, u32 datestamp);

void sub_0202DB98(GlobalTrade *globalTrade, u32 datestamp) {
    globalTrade->searchTradeDatestamp = datestamp;
}

u16 sub_0202DBA0(GlobalTrade *globalTrade);

u16 sub_0202DBA0(GlobalTrade *globalTrade) {
    return globalTrade->neverSet_EE;
}
