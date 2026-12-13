/* ov55_021D9E40: no Platinum/HGSS twin; hand-decompiled (k2e) */
#include "pch/global_pch.h"

#include "applications/naming_screen.h"
#include "overlay_manager.h"
#include "savedata.h"
#include "screen_fade.h"
#include "string_gf.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

void ov55_021DA27C(s32 param0);
void ov55_021D778C(UnkStruct_ov55_021D868C *param0);
void ov55_021D7504(UnkStruct_ov55_021D868C *param0);
s32 ov55_021D8A7C(UnkStruct_ov55_021D868C *param0, s32 param1);
BOOL ov55_021D9E34(const u16 *name);

int ov55_021D9E40(UnkStruct_ov55_021D868C *param0, int param1)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    u16 *name;

    if (IsScreenFadeDone()) {
        ov55_021DA27C(0);
        ov55_021D778C(param0);

        param0->namingArgs = NamingScreenArgs_Init(52, 7, 0, 7, SaveData_GetOptions(param0->saveData));
        param0->appMan = ApplicationManager_New(&gNamingScreenAppTemplate, param0->namingArgs, 52);
        param0->state = 25;

        name = sub_0202AEF0(wiFiList, param0->friendSlots[param0->cursor] - 1);

        if (!ov55_021D9E34(name)) {
            String_CopyChars(param0->namingArgs->textInputStr, name);
        } else {
            String_Clear(param0->namingArgs->textInputStr);
        }
    }

    return param1;
}

int ov55_021D9EC8(UnkStruct_ov55_021D868C *param0, int param1)
{
    if (ApplicationManager_Exec(param0->appMan)) {
        ApplicationManager_Free(param0->appMan);

        if (param0->namingArgs->returnCode == 0) {
            String_Copy(param0->unk_D4, param0->namingArgs->textInputStr);
            sub_0202AF0C(SaveData_GetWiFiList(param0->saveData), param0->friendSlots[param0->cursor] - 1, param0->unk_D4);
        }

        NamingScreenArgs_Free(param0->namingArgs);
        SetScreenColorBrightness(DS_SCREEN_MAIN, 0);
        SetScreenColorBrightness(DS_SCREEN_SUB, 0);
        ov55_021DA27C(0);
        StartScreenFade(0, 17, 17, 0, 6, 1, 52);
        ov55_021D7504(param0);
        ov55_021D8A7C(param0, param1);
        ov55_021DA27C(1);
        param0->state = 26;
    }

    return param1;
}
