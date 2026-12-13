/* ov55_021D868C: no Platinum/HGSS twin; hand-decompiled (k2) */
#include <nitro.h>

#include "bg_window.h"
#include "sprite.h"
#include "string_gf.h"
#include "system.h"
#include "text.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

int Appearance_GetData(int gender, int appearance, int param);
void Window_EraseMessageBox(Window *window, u8 skipTransfer);
void ov55_021D86D4(UnkStruct_ov55_021D868C *param0);
void ov55_021D8978(UnkStruct_ov55_021D868C *param0);

s32 ov55_021D868C(UnkStruct_ov55_021D868C *param0, s32 param1);

void ov55_021D88D0(UnkStruct_ov55_021D868C *param0);

void ov55_021D8A28(UnkStruct_ov55_021D868C *param0)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    int count = 0;
    int i;

    MI_CpuFill8(param0->friendSlots, 0, 32);

    for (i = 0; i < 32; i++) {
        String_Clear(param0->friendNames[i]);

        if (WiFiList_IsValidFriendData(wiFiList, i)) {
            String_CopyChars(param0->friendNames[i], sub_0202AEF0(wiFiList, i));
            param0->friendSlots[count] = i + 1;
            count++;
        }
    }
}

void ov55_021D8CBC(UnkStruct_ov55_021D868C *param0, s32 param1);
