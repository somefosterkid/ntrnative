#include "global.h"

#include "overlay_82.h"
#include "unk_02035900.h"
#include "overlay_82_battle_hall_app.h"


void ov82_0223F7B4(s32 netID, s32 unused, void *data, void *arg3) {
    BattleHallApp *context = arg3;

    context->numSelectionMsgsReceived = (u8)(context->numSelectionMsgsReceived + 1);
    if (netID != sub_0203769C()) {
        context->partnersSelectedCell = (u8) * (u16 *)((u8 *)data + 2);
        if (sub_0203769C() == 0) {
            if (context->selectionID != 0xFF) {
                context->partnersSelectedCell = 0U;
            } else {
                context->selectionID = (u8)(context->partnersSelectedCell + 0x14);
            }
        } else {
            context->selectionID = (u8) * (u16 *)((u8 *)data + 4);
        }
        *context->partnersLevel = *(u16 *)((u8 *)data + 6);
    }
}

void ov82_0223F808(void *arg0, s16 arg1, s16 arg2) {
    *((s16 *)&((BattleHallApp *)arg0)->commPayload[0]) = arg1;
    *((s16 *)&((BattleHallApp *)arg0)->commPayload[1]) = arg2;
}
