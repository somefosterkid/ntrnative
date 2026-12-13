/* ov55_021D8978: no Platinum/HGSS twin; hand-decompiled (k2b) */
#include <nitro.h>

#include "bg_window.h"
#include "string_gf.h"
#include "text.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"

typedef struct {
    TextColor colors[3];
} UnkStruct_ov55_021DA2BC;

extern const UnkStruct_ov55_021DA2BC ov55_021DA2BC;

void ov55_021D8978(UnkStruct_ov55_021D868C *param0)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    UnkStruct_ov55_021DA2BC genderColors = ov55_021DA2BC;
    int page = param0->cursor / 8;
    int i, friendIdx;
    BOOL printed;

    for (i = 0; i < 8; i++) {
        printed = FALSE;

        if (param0->friendSlots[page * 8 + i] != 0) {
            friendIdx = param0->friendSlots[page * 8 + i] - 1;

            if (WiFiList_IsValidFriendData(wiFiList, friendIdx)) {
                int gender = sub_0202AD2C(wiFiList, friendIdx, 8);

                Window_FillTilemap(&param0->listWindows[i], 0);
                Text_AddPrinterWithParamsAndColor(&param0->listWindows[i], FONT_SYSTEM, param0->friendNames[friendIdx], 1, 1, TEXT_SPEED_NO_TRANSFER, genderColors.colors[gender], NULL);
                printed = TRUE;
            }
        }

        if (printed == FALSE) {
            Window_ClearAndScheduleCopyToVRAM(&param0->listWindows[i]);
        } else {
            Window_CopyToVRAM(&param0->listWindows[i]);
        }
    }
}
