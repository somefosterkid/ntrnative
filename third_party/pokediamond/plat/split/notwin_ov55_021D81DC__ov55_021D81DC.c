/* ov55_021D81DC: no Platinum/HGSS twin; hand-decompiled (k2c) */
#include <nitro.h>

#include "screen_fade.h"
#include "sound_playback.h"
#include "system.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021D8044(UnkStruct_ov55_021D868C *param0);
void ov55_021DA0A4(UnkStruct_ov55_021D868C *param0, int param1);

int ov55_021D81DC(UnkStruct_ov55_021D868C *param0, int param1)
{
    if (!IsScreenFadeDone()) {
        return param1;
    }

    if (gSystem.pressedKeys & PAD_BUTTON_A) {
        Sound_PlayEffect(1500);

        switch (param0->cursor) {
        case 0:
            param0->cursor = 0;
            param0->unk_3CB = 0;
            param0->unk_3C9 = 0;
            param0->unk_3CA = 0;
            param0->state = 2;
            break;
        case 1:
            param0->state = 7;
            break;
        case 2:
            param0->state = 18;
            break;
        case 3:
            param0->state = 17;
            break;
        }
    } else if (gSystem.pressedKeys & PAD_BUTTON_B) {
        Sound_PlayEffect(1500);
        param0->state = 17;
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_UP) {
        if (param0->cursor != 0) {
            Sound_PlayEffect(1500);
            param0->cursor--;
            ov55_021D8044(param0);
        }
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_DOWN) {
        if (param0->cursor < 3) {
            Sound_PlayEffect(1500);
            param0->cursor++;
            ov55_021D8044(param0);
        }
    }

    return param1;
}

int ov55_021D82C0(UnkStruct_ov55_021D868C *param0, int param1)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    BOOL hasFreeSlot = FALSE;
    int i;

    for (i = 0; i < 32; i++) {
        if (!WiFiList_IsValidFriendData(wiFiList, i)) {
            hasFreeSlot = TRUE;
        }
    }

    if (hasFreeSlot) {
        StartScreenFade(0, 16, 16, 0, 6, 1, 52);
        param0->state = 8;
    } else {
        ov55_021DA0A4(param0, 29);
        param0->state = 15;
    }

    return param1;
}
