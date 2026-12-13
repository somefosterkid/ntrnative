/* ov55_021D8584: no Platinum/HGSS twin; hand-decompiled (k2c) */
#include <nitro.h>
#include <dwc.h>

#include "menu.h"
#include "string_gf.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021DA0A4(UnkStruct_ov55_021D868C *param0, int param1);
void ov55_021DA214(UnkStruct_ov55_021D868C *param0);
int ov55_021DA224(SaveData *saveData, int slot, u64 friendKey);

int ov55_021D8584(UnkStruct_ov55_021D868C *param0, int param1)
{
    WiFiList *wiFiList;
    BOOL success;
    u64 friendKey;
    int i;
    int ret = Menu_ProcessInputAndHandleExit(param0->menu, 52);

    if (ret == MENU_NOTHING_CHOSEN) {
        return param1;
    }

    if (ret == 0) {
        wiFiList = SaveData_GetWiFiList(param0->saveData);

        for (i = 0; i < 32; i++) {
            if (WiFiList_IsValidFriendData(wiFiList, i)) {
                continue;
            }

            friendKey = String_AtoI(param0->unk_D8, &success);

            if (DWC_CreateFriendKey(WiFiList_GetUserData(wiFiList)) == friendKey) {
                success = FALSE;
            }

            if (success) {
                ret = ov55_021DA224(param0->saveData, i, friendKey);

                if (ret == 0) {
                    sub_0202AF0C(wiFiList, i, param0->unk_D4);
                    sub_0202AE2C(wiFiList, i, 8, 2);
                    break;
                } else if (ret == -1) {
                    ov55_021DA0A4(param0, 26);
                    param0->state = 15;
                    return param1;
                } else if (ret == -2) {
                    ov55_021DA0A4(param0, 30);
                    param0->state = 15;
                    return param1;
                }
            } else {
                ov55_021DA0A4(param0, 26);
                param0->state = 15;
                return param1;
            }
        }
    }

    ov55_021DA214(param0);
    param0->state = 6;
    return param1;
}
