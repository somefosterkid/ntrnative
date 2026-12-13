/* ov55_021DA224: no Platinum/HGSS twin; hand-decompiled (k2d) */
#include <nitro.h>
#include <dwc.h>

#include "savedata.h"
#include "unk_0203909C.h"
#include "wifi_list.h"

int ov55_021DA224(SaveData *saveData, int slot, u64 friendKey)
{
    int unused;

    if (saveData != NULL) {
        if (!DWC_CheckFriendKey(WiFiList_GetUserData(SaveData_GetWiFiList(saveData)), friendKey)) {
            return -1;
        }

        if (!sub_02039140(saveData, friendKey, &unused)) {
            return -2;
        }

        DWC_CreateFriendKeyToken(sub_0202AED8(SaveData_GetWiFiList(saveData), slot), friendKey);
    }

    return 0;
}
