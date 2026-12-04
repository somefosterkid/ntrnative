#include "global.h"
struct BattleCastleOpponentApp;

#include "unk_02035900.h"
#include "overlay_83_battle_castle_opponent_app.h"

void ov83_022451B8(s32 netID, s32 unused, void *data, void *context);

void ov83_02245210(BattleCastleOpponentApp *arg0, u16 arg1);

void ov83_02244D0C(BattleCastleOpponentApp *arg0, u32, u32);
void ov83_02245220(u32 param_1, u32 param_2, void *param_3, struct BattleCastleOpponentApp *param_4);

void ov83_02245248(struct BattleCastleOpponentApp *arg0);

void ov83_022451B8(s32 netID, s32 unused, void *data, void *context) {
    BattleCastleOpponentApp *app = context;
    u16 *payload = data;

    app->msgsReceived = (u8)(app->msgsReceived + 1);
    if (netID != sub_0203769C()) {
        app->partnerSlot = (u8)payload[1];
        if (sub_0203769C() == 0) {
            if (app->slotID != 0xFF) {
                app->partnerSlot = 0U;
                return;
            }
            app->slotID = (u8)(app->partnerSlot + app->exitSlot);
            app->selectedLevelAdjustment = payload[4];
            app->selectedMenuEntry = payload[5];
            return;
        }
        app->slotID = (u8)payload[2];
        app->selectedLevelAdjustment = payload[4];
        app->selectedMenuEntry = payload[5];
    }
}

void ov83_02245210(BattleCastleOpponentApp *arg0, u16 arg1) {
    arg0->commPayload[0] = arg1;
    arg0->commPayload[1] = (s16)arg0->selectedMonSlot;
}

void ov83_02245220(u32 param_1, u32 param_2, void *param_3, BattleCastleOpponentApp *param_4) {
    u16 uVar1;

    uVar1 = sub_0203769C();
    if (param_1 != uVar1) {
        *((s8 *)&param_4->partnersSelectedSlot) = (s8) * (u16 *)(param_3 + 2);
        ov83_02244D0C(param_4, param_4->partnersSelectedSlot, 1);
    }
    return;
}

void ov83_02245248(BattleCastleOpponentApp *arg0) {
    *((s16 *)&arg0->commPayload[0]) = 1;
}
