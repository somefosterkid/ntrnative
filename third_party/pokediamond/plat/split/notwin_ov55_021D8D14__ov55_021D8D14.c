/* ov55_021D8D14: no Platinum/HGSS twin; hand-decompiled (k2b) */
#include <nitro.h>
#include <dwc.h>

#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "list_menu.h"
#include "message.h"
#include "screen_fade.h"
#include "sound_playback.h"
#include "sprite.h"
#include "string_gf.h"
#include "string_list.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D868C.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

/* string_template.h pulls pokemon.h (species.h ALIGN_4 fails under these flags) */
void StringTemplate_SetPlayerName(struct StringTemplate *template, u32 idx, const TrainerInfo *playerInfo);
void StringTemplate_Format(const struct StringTemplate *template, String *dst, const String *fmtString);

typedef struct {
    u32 entryID;
    u32 index;
} UnkStruct_ov55_021DA3D8;

extern const ListMenuTemplate ov55_021DA3F8;
extern const ListMenuTemplate ov55_021DA418;
extern const UnkStruct_ov55_021DA3D8 ov55_021DA3D8[4];
extern const UnkStruct_ov55_021DA3D8 ov55_021DA438[4];

void ov55_021D8CBC(UnkStruct_ov55_021D868C *param0, s32 param1);
void ov55_021D93F8(UnkStruct_ov55_021D868C *param0, u64 friendKey);
void ov55_021DA0A4(UnkStruct_ov55_021D868C *param0, int param1);
void ov55_021DA15C(UnkStruct_ov55_021D868C *param0, int param1);
void ov55_021DA214(UnkStruct_ov55_021D868C *param0);

s32 ov55_021D8D14(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    if (param0->unk_3CC && gSystem.pressedKeys) {
        ov55_021DA214(param0);
        Sprite_SetDrawFlag(param0->sprites[8], 1);
        Sprite_SetDrawFlag(param0->sprites[9], 1);
        param0->unk_3CC = 0;
    } else if (gSystem.pressedKeys & PAD_BUTTON_A) {
        Sound_PlayEffect(1500);

        if (param0->unk_3CB) {
            param0->state = 6;
        } else if (param0->friendSlots[param0->cursor] != 0) {
            param0->state = 4;
        }
    } else if (gSystem.pressedKeys & PAD_BUTTON_B) {
        Sound_PlayEffect(1500);
        param0->state = 6;
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_UP) {
        if (param0->unk_3C9 != 0) {
            param0->unk_3C9--;
            Sound_PlayEffect(1500);
            ov55_021D8CBC(param0, -1);
        }
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_DOWN) {
        if (param0->unk_3C9 < 4) {
            param0->unk_3C9++;
            Sound_PlayEffect(1500);
            ov55_021D8CBC(param0, 1);
        }
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_LEFT) {
        if (param0->unk_3CB == 0) {
            param0->unk_3CA = 1 - param0->unk_3CA;
            Sound_PlayEffect(1500);
            ov55_021D8CBC(param0, -4);
        }
    } else if (gSystem.pressedKeysRepeatable & PAD_KEY_RIGHT) {
        if (param0->unk_3CB == 0) {
            param0->unk_3CA = 1 - param0->unk_3CA;
            Sound_PlayEffect(1500);
            ov55_021D8CBC(param0, 4);
        }
    }

    if (param0->state != 3) {
        Sprite_SetDrawFlag(param0->sprites[8], 0);
        Sprite_SetDrawFlag(param0->sprites[9], 0);
    }

    return param1;
}

s32 ov55_021D8E6C(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    WiFiList *wiFiList = SaveData_GetWiFiList(param0->saveData);
    ListMenuTemplate template;
    TrainerInfo *trainerInfo;
    int count, i;

    if (sub_0202AD2C(wiFiList, param0->friendSlots[param0->cursor] - 1, 8) == 2) {
        template = ov55_021DA418;
        count = 4;
        param0->menuItems = StringList_New(count, 52);

        for (i = 0; i < count; i++) {
            StringList_AddFromMessageBank(param0->menuItems, param0->msgLoader, ov55_021DA3D8[i].entryID, ov55_021DA3D8[i].index);
        }
    } else {
        template = ov55_021DA3F8;
        count = 4;
        param0->menuItems = StringList_New(count, 52);

        for (i = 0; i < count; i++) {
            StringList_AddFromMessageBank(param0->menuItems, param0->msgLoader, ov55_021DA438[i].entryID, ov55_021DA438[i].index);
        }
    }

    if (Window_IsInUse(&param0->menuWindow)) {
        Window_Remove(&param0->menuWindow);
    }

    Window_Add(param0->bgConfig, &param0->menuWindow, 2, 16, 9, 15, count * 2, 13, 0x3B - count * 2);
    Window_DrawStandardFrame(&param0->menuWindow, 1, 0x1D9, 11);

    template.choices = param0->menuItems;
    template.window = &param0->menuWindow;

    param0->listMenu = ListMenu_New(&template, 0, 0, 52);
    Window_CopyToVRAM(&param0->menuWindow);

    trainerInfo = TrainerInfo_New(52);
    TrainerInfo_SetName(trainerInfo, sub_0202AEF0(wiFiList, param0->friendSlots[param0->cursor] - 1));
    StringTemplate_SetPlayerName(param0->strTemplate, 0, trainerInfo);
    ov55_021DA0A4(param0, 12);
    Heap_Free(trainerInfo);

    param0->listPos = 0;
    param0->state = 5;

    return param1;
}

s32 ov55_021D8FE4(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    u32 input;
    u16 prevPos;

    if (Text_IsPrinterActive(param0->printerId)) {
        return param1;
    }

    input = ListMenu_ProcessInput(param0->listMenu);
    prevPos = param0->listPos;
    ListMenu_CalcTrueCursorPos(param0->listMenu, &param0->listPos);

    if (prevPos != param0->listPos) {
        Sound_PlayEffect(1500);
    }

    switch (input) {
    case 0xffffffff:
        return param1;
    case 0xfffffffe:
        Sound_PlayEffect(1500);
        Sprite_SetDrawFlag(param0->sprites[8], 1);
        Sprite_SetDrawFlag(param0->sprites[9], 1);
        param0->state = 3;
        break;
    default:
        Sound_PlayEffect(1500);

        if (input == 20) {
            Bg_ClearTilemap(param0->bgConfig, 3);
            StartScreenFade(0, 0, 0, 0, 6, 1, 52);
        }

        param0->state = input;
        break;
    }

    ov55_021DA214(param0);
    Window_EraseStandardFrame(&param0->menuWindow, 0);
    Window_Remove(&param0->menuWindow);
    ListMenu_Free(param0->listMenu, NULL, NULL);
    StringList_Free(param0->menuItems);

    return param1;
}

s32 ov55_021D90D8(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    WiFiList *wiFiList;
    u64 friendKey;
    TrainerInfo *trainerInfo;

    if (param0->friendSlots[param0->cursor] != 0) {
        wiFiList = SaveData_GetWiFiList(param0->saveData);
        friendKey = DWC_GetFriendKey(sub_0202AED8(wiFiList, param0->friendSlots[param0->cursor] - 1));

        if (friendKey != 0) {
            trainerInfo = TrainerInfo_New(52);
            TrainerInfo_SetName(trainerInfo, sub_0202AEF0(wiFiList, param0->friendSlots[param0->cursor] - 1));
            Sound_PlayEffect(1500);
            ov55_021D93F8(param0, friendKey);
            StringTemplate_SetPlayerName(param0->strTemplate, 0, trainerInfo);
            ov55_021DA15C(param0, 31);
            param0->unk_3CC = 1;
            Heap_Free(trainerInfo);
        }
    }

    param0->state = 3;
    return param1;
}

s32 ov55_021D9184(UnkStruct_ov55_021D868C *param0, s32 param1)
{
    u64 friendKey = DWC_CreateFriendKey(WiFiList_GetUserData(SaveData_GetWiFiList(param0->saveData)));
    u32 xOffset;

    Bg_ClearTilemap(param0->bgConfig, 3);
    GfGfxLoader_LoadScrnData(89, 7, param0->bgConfig, 1, 0, 0, 0, 52);

    if (Window_IsInUse(&param0->unk_398)) {
        Window_Remove(&param0->unk_398);
    }

    Window_Add(param0->bgConfig, &param0->unk_398, 3, 1, 0, 20, 3, 13, 0x139);
    Window_FillTilemap(&param0->unk_398, 0);
    StringTemplate_SetPlayerName(param0->strTemplate, 0, SaveData_GetTrainerInfo(param0->saveData));
    MessageLoader_GetString(param0->msgLoader, 22, param0->strBuf);
    StringTemplate_Format(param0->strTemplate, param0->unk_C0, param0->strBuf);
    Text_AddPrinterWithParamsAndColor(&param0->unk_398, FONT_MESSAGE, param0->unk_C0, 0, 4, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(15, 14, 0), NULL);
    Window_CopyToVRAM(&param0->unk_398);

    if (Window_IsInUse(&param0->msgWindow)) {
        Window_Remove(&param0->msgWindow);
    }

    Window_Add(param0->bgConfig, &param0->msgWindow, 3, 6, 13, 21, 8, 13, 100);
    Window_FillTilemap(&param0->msgWindow, 0);

    if (friendKey == 0) {
        MessageLoader_GetString(param0->msgLoader, 24, param0->unk_BC);
    } else {
        MessageLoader_GetString(param0->msgLoader, 23, param0->unk_BC);
    }

    xOffset = (168 - Font_CalcMaxLineWidth(FONT_SYSTEM, param0->unk_BC, 0)) / 2;
    Text_AddPrinterWithParamsAndColor(&param0->msgWindow, FONT_SYSTEM, param0->unk_BC, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    Window_CopyToVRAM(&param0->msgWindow);

    if (friendKey != 0) {
        ov55_021D93F8(param0, friendKey);

        if (Window_IsInUse(&param0->menuWindow)) {
            Window_Remove(&param0->menuWindow);
        }

        Window_Add(param0->bgConfig, &param0->menuWindow, 3, 9, 8, 14, 2, 13, 50);
        MessageLoader_GetString(param0->msgLoader, 27, param0->strBuf);
        StringTemplate_Format(param0->strTemplate, param0->unk_BC, param0->strBuf);
        Window_FillTilemap(&param0->menuWindow, 0);
        xOffset = Font_CalcCenterAlignment(FONT_SYSTEM, param0->unk_BC, 0, 112);
        Text_AddPrinterWithParamsAndColor(&param0->menuWindow, FONT_SYSTEM, param0->unk_BC, xOffset, 0, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
        Window_CopyToVRAM(&param0->menuWindow);
    }

    param0->state = 19;
    return param1;
}
