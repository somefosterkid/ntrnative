#include "unk_0203909C.h"

#include <dwc.h>
#include <nitro.h>
#include <string.h>

#include "struct_decls/wi_fi_list.h"

#include "comm_manager.h"
#include "communication_information.h"
#include "communication_system.h"
#include "savedata.h"
#include "string_gf.h"
#include "trainer_info.h"
#include "wifi_list.h"

int sub_0203909C(SaveData *saveData, DWCFriendData *param1, int *param2);

int sub_02039140(SaveData *saveData, u64 param1, int *param2);

BOOL sub_020391DC(SaveData *saveData, int *param1, enum HeapID heapID);

void sub_02039298(SaveData *saveData, int param1, int param2, enum HeapID heapID, int param4)
{
    WiFiList *v0 = SaveData_GetWiFiList(saveData);
    DWCFriendData *v1 = sub_0202AED8(v0, param2);
    TrainerInfo *v2 = CommInfo_TrainerInfo(param1);
    DWCFriendData *v3;
    String *v4;

    if (param4 != 2) {
        v3 = CommInfo_DWCFriendData(param1);
        MI_CpuCopy8(v3, v1, sizeof(DWCFriendData));
    }

    if (param4 == 0) {
        v4 = TrainerInfo_NameNewString(v2, heapID);
        sub_0202AF0C(v0, param2, v4);
        String_Free(v4);
        sub_0202AE2C(v0, param2, 8, TrainerInfo_Gender(v2));
        sub_0202AE2C(v0, param2, 0, TrainerInfo_ID(v2));
    } else if (param4 == 1) {
        if (sub_0202AD2C(v0, param2, 8) == 2) {
            sub_0202AE2C(v0, param2, 8, TrainerInfo_Gender(v2));
            sub_0202AE2C(v0, param2, 0, TrainerInfo_ID(v2));
        }
    }

    v4 = String_Init(120, heapID);

    String_CopyChars(v4, sub_02032F54(param1));
    sub_0202AF50(v0, param2, v4);
    String_Free(v4);
    sub_0202AE2C(v0, param2, 7, TrainerInfo_Appearance(v2));
    CommInfo_SavePlayerRecord(saveData);
}

int sub_02039390(SaveData *saveData, int param1);
