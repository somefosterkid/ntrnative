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

void ov55_021D88D0(UnkStruct_ov55_021D868C *param0)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    int page = param0->cursor / 8;
    int i, friendIdx, appearance, gender, index;

    for (i = 0; i < 8; i++) {
        Sprite_SetDrawFlag(param0->sprites[i], 0);

        if (param0->friendSlots[page * 8 + i] != 0) {
            friendIdx = param0->friendSlots[page * 8 + i] - 1;
            appearance = sub_0202AD2C(wiFiList, friendIdx, 7);
            gender = sub_0202AD2C(wiFiList, friendIdx, 8);

            if (gender != 2) {
                index = Appearance_GetData(gender, appearance, 0);
                GX_LoadOBJPltt((u8 *)param0->trainerPalettes + index * 32, (i + 7) * 32, 32);
                Sprite_SetExplicitPalette(param0->sprites[i], i + 7);
                Sprite_SetAnim(param0->sprites[i], index);
                Sprite_SetDrawFlag(param0->sprites[i], 1);
            }
        }
    }
}

void ov55_021D8A28(UnkStruct_ov55_021D868C *param0);

void ov55_021D8CBC(UnkStruct_ov55_021D868C *param0, s32 param1);
