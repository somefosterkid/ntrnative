#include "global.h"

#include "field_system.h"
#include "overlay_65_trade_room.h"
#include "unk_02035900.h"
#include "unk_0208F658.h"

s32 ov65_0221DE24(TradeRoom *, s32, s32);

s32 ov65_0221DE64(int, Party *, s32);

s32 sub_0208F66C(u32 param_1);

void sub_0208F680(s32 senderNetId, s32 unused, void *data, FieldSystem *fieldSystemPtr) {
    s32 v0;
    TradeRoom *v1;

    v1 = fieldSystemPtr->unk88;
    if (senderNetId != sub_0203769C()) {
        memcpy(v1->partnerParty, data, 0x590U);
        v0 = v1->partyReceiveCount + 1;
        v1->partyReceiveCount = v0;
        if ((s32)(v0 * 0x590) >= 0x590) {
            if (sub_0203769C() == 1) {
                ov65_0221DE24(v1, 0x1B, 0);
            } else {
                ov65_0221DE64(sub_0203769C(), v1->playerParty, v1->partySendCount);
            }
        } else {
            ov65_0221DE64(sub_0203769C(), v1->playerParty, v1->partySendCount);
        }
        v1->partySendCount = (s32)(v1->partySendCount + 1);
    }
}

void sub_0208F6F4(u32 param_1, u32 param_2, u8 *param_3, FieldSystem *fieldSystem) {
    u16 uVar1;
    s32 iVar2;
    TradeRoom *tradeRoom;

    tradeRoom = fieldSystem->unk88;
    uVar1 = sub_0203769C();
    if (param_1 != uVar1) {
        iVar2 = sub_0208F66C((u32)*param_3);
        tradeRoom->selectedSlot[1] = iVar2;
    }
    return;
}

void sub_0208F714(s32 param_1, u32 param_2, u8 *param_3, FieldSystem *fieldSystem) {
    fieldSystem->unk88->partnerSyncStatus[param_1] = (u32)*param_3;
    return;
}

void sub_0208F724(void) {
    return;
}

void sub_0208F728(void) {
    return;
}
