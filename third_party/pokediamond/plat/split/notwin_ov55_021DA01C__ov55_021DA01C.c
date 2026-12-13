/* ov55_021DA01C: no Platinum/HGSS twin; hand-decompiled (k2d) */
#include <nitro.h>

#include "menu.h"
#include "sprite.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

void sub_02028468(WiFiList *wiFiList, int slot);
void ov55_021DA214(UnkStruct_ov55_021D868C *param0);

int ov55_021DA01C(UnkStruct_ov55_021D868C *param0, int param1)
{
    u32 input = Menu_ProcessInputAndHandleExit(param0->menu, 52);

    if (input == MENU_NOTHING_CHOSEN) {
        return param1;
    }

    if (input == 0) {
        sub_02028468(SaveData_GetWiFiList(param0->saveData), param0->friendSlots[param0->cursor] - 1);
        param0->state = 2;
    } else {
        Sprite_SetDrawFlag(param0->sprites[8], 1);
        Sprite_SetDrawFlag(param0->sprites[9], 1);
        param0->state = 3;
    }

    ov55_021DA214(param0);
    return param1;
}
