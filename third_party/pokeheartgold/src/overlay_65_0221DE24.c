#include "global.h"
struct TradeRoom;

#include "party.h"
#include "unk_02035900.h"
#include "overlay_65_trade_room.h"

void ov65_0221DE10(int, s32, s32);

void ov65_0221DE24(struct TradeRoom *param_1, s32 param_2, s32 param_3);

void *ov65_0221DE58(Party *party, int index);

void ov65_0221DE24(TradeRoom *param_1, s32 param_2, s32 param_3) {
    u16 uVar1;

    if ((param_3 != *((s32 *)&param_1->lastSyncedValue)) || (param_2 != *((s32 *)&param_1->lastSyncedCmd))) {
        uVar1 = sub_0203769C();
        ov65_0221DE10(uVar1, param_2, param_3);
        *((s32 *)&param_1->lastSyncedValue) = param_3;
        *((s32 *)&param_1->lastSyncedCmd) = param_2;
    }
    return;
}

void *ov65_0221DE58(Party *party, int index) {
    return (u8 *)party + (0x590 * index);
}
