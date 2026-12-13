/* ov55_021D8A7C: no Platinum/HGSS twin; hand-decompiled (k2b) */
#include <nitro.h>

#include "bg_window.h"
#include "graphics.h"
#include "message.h"
#include "sprite.h"
#include "string_gf.h"
#include "text.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void ov55_021D86D4(UnkStruct_ov55_021D868C *param0);
void ov55_021D88D0(UnkStruct_ov55_021D868C *param0);
void ov55_021D8978(UnkStruct_ov55_021D868C *param0);
void ov55_021D8A28(UnkStruct_ov55_021D868C *param0);

s32 ov55_021D8A7C(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    int i, tilemapLeft;

    Bg_ClearTilemap(param0->bgConfig, 3);
    Graphics_LoadTilesToBgLayer(89, 2, param0->bgConfig, 0, 0, 0, 0, 52);
    GfGfxLoader_LoadScrnData(89, 8, param0->bgConfig, 0, 0, 0, 0, 52);
    GfGfxLoader_LoadScrnData(89, 5, param0->bgConfig, 1, 0, 0, 0, 52);

    if (Window_IsInUse(&param0->unk_398)) {
        Window_Remove(&param0->unk_398);
    }

    Window_Add(param0->bgConfig, &param0->unk_398, 3, 1, 0, 13, 3, 13, 0x171);
    Window_FillTilemap(&param0->unk_398, 0);
    MessageLoader_GetString(param0->msgLoader, 5, param0->unk_C0);
    Text_AddPrinterWithParamsAndColor(&param0->unk_398, FONT_MESSAGE, param0->unk_C0, 0, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    Window_CopyToVRAM(&param0->unk_398);

    if (Window_IsInUse(&param0->unk_348[3])) {
        Window_Remove(&param0->unk_348[3]);
    }

    Window_Add(param0->bgConfig, &param0->unk_348[3], 3, 15, 21, 8, 2, 13, 0x135);
    Window_FillTilemap(&param0->unk_348[3], 0);
    MessageLoader_GetString(param0->msgLoader, 7, param0->unk_C4[3]);
    Text_AddPrinterWithParamsAndColor(&param0->unk_348[3], FONT_SYSTEM, param0->unk_C4[3], 0, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_CopyToVRAM(&param0->unk_348[3]);

    ov55_021D8A28(param0);

    for (i = 0; i < 8; i++) {
        if (i < 4) {
            tilemapLeft = 5;
        } else {
            tilemapLeft = 20;
        }

        if (Window_IsInUse(&param0->listWindows[i])) {
            Window_Remove(&param0->listWindows[i]);
        }

        Window_Add(param0->bgConfig, &param0->listWindows[i], 3, tilemapLeft, (i % 4) * 4 + 5, 8, 2, 13, 0x135 - (i + 1) * 24);
        Window_FillTilemap(&param0->listWindows[i], 0);
        Window_CopyToVRAM(&param0->listWindows[i]);
    }

    ov55_021D86D4(param0);
    ov55_021D8978(param0);
    ov55_021D88D0(param0);

    Sprite_SetAnim(param0->sprites[8], 0);
    Sprite_SetAnim(param0->sprites[9], 1);
    Sprite_SetDrawFlag(param0->sprites[8], 1);
    Sprite_SetDrawFlag(param0->sprites[9], 1);

    param0->state = 3;
    return param1;
}
