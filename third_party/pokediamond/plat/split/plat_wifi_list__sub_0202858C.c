#include "wifi_list.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "struct_defs/wi_fi_list.h"

#include "assert.h"
#include "rtc.h"
#include "savedata.h"
#include "string_gf.h"
#include "unk_02038FFC.h"

int WiFiList_SaveSize(void);

void WiFiList_Init(WiFiList *wiFiList);

DWCUserData *WiFiList_GetUserData(WiFiList *wiFiList);

u32 sub_0202AD2C(WiFiList *wiFiList, int param1, int param2);

void sub_0202AE2C(WiFiList *wiFiList, int param1, int param2, u32 param3);

DWCFriendData *sub_0202AED8(WiFiList *wiFiList, int param1);

u16 *sub_0202AEF0(WiFiList *wiFiList, int param1);

void sub_0202AF0C(WiFiList *wiFiList, int param1, String *param2);

u16 *sub_0202AF34(WiFiList *wiFiList, int param1);

void sub_0202AF50(WiFiList *wiFiList, int param1, String *param2);

BOOL WiFiList_IsValidFriendData(WiFiList *wiFiList, int param1);

int WiFiList_GetValidFriendsCount(WiFiList *wiFiList);

int sub_0202AFB4(WiFiList *wiFiList);

void sub_0202AFD4(WiFiList *wiFiList, int param1);

void sub_0202B088(WiFiList *wiFiList, int param1, int param2);

void sub_0202B0F8(WiFiList *wiFiList)
{
    int i, v1 = -1;

    for (i = 0; i < 32; i++) {
        if (WiFiList_IsValidFriendData(wiFiList, i)) {
            if (v1 != -1) {
                sub_0202B088(wiFiList, v1, i);

                i = -1;
                v1 = -1;
            }
        } else if (v1 == -1) {
            v1 = i;
        }
    }
}

void WiFiList_SetHostFriendCurrentDate(WiFiList *wiFiList, int hostFriendID);

void sub_0202B174(WiFiList *wiFiList, int param1, int param2, int param3, int param4);

void sub_0202B1D0(WiFiList *wiFiList, int param1, int param2);

void sub_0202B1F8(WiFiList *wiFiList, int param1, int param2);

void sub_0202B220(WiFiList *wiFiList, int param1, int param2);

void sub_0202B248(WiFiList *wiFiList, int param1, int param2);

void sub_0202B270(WiFiList *wiFiList, int param1, int param2);

WiFiList *SaveData_GetWiFiList(SaveData *saveData);
