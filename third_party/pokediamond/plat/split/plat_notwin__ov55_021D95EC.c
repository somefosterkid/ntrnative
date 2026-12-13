/* ov55_021D95EC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "dwc.h"
#include "appearance.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "font.h"
#include "graphics.h"
#include "heap.h"
#include "message.h"
#include "pokemon_sprite.h"
#include "savedata.h"
#include "screen_fade.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "trainer_info.h"
#include "wifi_list.h"

#include "../notwin/ov55_021D95EC.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov55_021D7720(void *);
void ov55_021D8140(void *);
void ov55_021D7AA4(BgConfig *);
void ov55_021D9474(void);
void ov55_021D9574(void);
void ov55_021D80F0(Window *, String *, s32, s32, u32);
u32 sub_0202822C(void *, s32, s32);
void sub_02068FE0(PokemonSpriteTemplate *, u16, s32, u8);

s32 ov55_021D95EC(UnkStruct_ov55_021D95EC *arg0, s32 arg1)
{
    TrainerInfo *profile;
    void *wifi;
    s32 idx;
    TrainerInfo *profile2;
    u16 *buf;
    u32 v5;
    u32 v6;
    u32 v;
    s32 i;
    s32 j;
    s32 x;
    PokemonSpriteTemplate sp_sprite;

    wifi = SaveData_GetWiFiList(arg0->unk_08);
    idx = arg0->unk_18[arg0->unk_3C8] - 1;
    if (!IsScreenFadeDone()) {
        return arg1;
    }

    ov55_021D7720(arg0);
    ov55_021D8140(arg0);
    ov55_021D7AA4(arg0->unk_04);
    arg0->unk_04 = BgConfig_New(0x34);
    ov55_021D9474();
    ov55_021D9574();
    GfGfxLoader_LoadCharData((void *)0x59, 2, arg0->unk_04, 1, 0, 0, 0, 0x34);
    GfGfxLoader_LoadScrnData(0x59, 8, arg0->unk_04, 1, 0, 0, 0, 0x34);
    GfGfxLoader_LoadScrnData(0x59, 6, arg0->unk_04, 2, 0, 0, 0, 0x34);

    if (Window_IsInUse(&arg0->unk_398)) {
        Window_Remove(&arg0->unk_398);
    }
    Window_Add(arg0->unk_04, &arg0->unk_398, 3, 1, 0, 0x14, 3, 0xD, 0x19D);
    Window_FillTilemap(&arg0->unk_398, 0);
    profile = TrainerInfo_New(0x34);
    TrainerInfo_SetName(profile, sub_0202AEF0(wifi, idx));
    StringTemplate_SetPlayerName(arg0->unk_0C, 0, profile);
    MessageLoader_GetString(arg0->unk_10, 0xD, arg0->unk_B8);
    StringTemplate_Format(arg0->unk_0C, arg0->unk_C0, arg0->unk_B8);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_398, 1, arg0->unk_C0, 0, 4, 0xFF, 0xF0E00, NULL);
    Window_CopyToVRAM(&arg0->unk_398);

    if (Window_IsInUse(&arg0->unk_388)) {
        Window_Remove(&arg0->unk_388);
    }
    Window_Add(arg0->unk_04, &arg0->unk_388, 3, 2, 0x12, 8, 2, 0xD, 0x141);
    Window_FillTilemap(&arg0->unk_388, 0);
    StringTemplate_SetPlayerName(arg0->unk_0C, 0, profile);
    MessageLoader_GetString(arg0->unk_10, 6, arg0->unk_B8);
    StringTemplate_Format(arg0->unk_0C, arg0->unk_C0, arg0->unk_B8);
    ov55_021D80F0(&arg0->unk_388, arg0->unk_C0, 0xFF, 0x40, 0xF0E00);
    Window_CopyToVRAM(&arg0->unk_388);

    arg0->unk_DC = PokemonSpriteManager_New(0x34);
    v6 = sub_0202822C(wifi, idx, 7);
    v5 = sub_0202822C(wifi, idx, 8);
    sub_02068FE0(&sp_sprite, (u16)Appearance_GetData(v5, v6, 1), 2, (u8)v5);
    arg0->unk_E0 = PokemonSpriteManager_CreateSprite(arg0->unk_DC, &sp_sprite, 0x36, 0x54, 0, 0, 0, 0);

    if (v5 == 1) {
        buf = Bg_GetTilemapBuffer(arg0->unk_04, 2);
        for (i = 0x10; i < 0x15; i++) {
            for (j = 0; j < 0xC; j++) {
                buf[i * 0x20 + j] = (buf[i * 0x20 + j] & 0xFFF) + 0x1000;
            }
        }
        Bg_CopyTilemapBufferToVRAM(arg0->unk_04, 2);
    }

    if (Window_IsInUse(&arg0->unk_348)) {
        Window_Remove(&arg0->unk_348);
    }
    Window_Add(arg0->unk_04, &arg0->unk_348, 3, 0xF, 4, 0x10, 0x13, 0xD, 2);
    Window_FillTilemap(&arg0->unk_348, 0);
    MessageLoader_GetString(arg0->unk_10, 0xE, arg0->unk_C4);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C4, 0, 2, 0xFF, 0x10200, NULL);

    profile2 = TrainerInfo_New(0x34);
    TrainerInfo_SetName(profile2, sub_0202AF34(wifi, idx));
    StringTemplate_SetPlayerName(arg0->unk_0C, 0, profile2);
    Heap_Free(profile2);
    MessageLoader_GetString(arg0->unk_10, 0x2A, arg0->unk_B8);
    StringTemplate_Format(arg0->unk_0C, arg0->unk_C4, arg0->unk_B8);
    x = 0x78 - Font_CalcMaxLineWidth(0, arg0->unk_C4, 0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C4, x, 2, 0xFF, 0x10200, NULL);

    MessageLoader_GetString(arg0->unk_10, 0xF, arg0->unk_C8);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C8, 0, 0x18, 0xFF, 0x10200, NULL);

    v = sub_0202822C(wifi, idx, 1);
    StringTemplate_SetNumber(arg0->unk_0C, 0, v, 4, 1, 1);
    MessageLoader_GetString(arg0->unk_10, 0x10, arg0->unk_B8);
    StringTemplate_Format(arg0->unk_0C, arg0->unk_C0, arg0->unk_B8);
    x = 0x78 - Font_CalcMaxLineWidth(0, arg0->unk_C0, 0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C0, x, 0x27, 0xFF, 0x10200, NULL);

    v = sub_0202822C(wifi, idx, 2);
    StringTemplate_SetNumber(arg0->unk_0C, 0, v, 4, 1, 1);
    MessageLoader_GetString(arg0->unk_10, 0x11, arg0->unk_B8);
    StringTemplate_Format(arg0->unk_0C, arg0->unk_C0, arg0->unk_B8);
    x = 0x78 - Font_CalcMaxLineWidth(0, arg0->unk_C0, 0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C0, x, 0x35, 0xFF, 0x10200, NULL);

    MessageLoader_GetString(arg0->unk_10, 0x12, arg0->unk_C0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C0, 0, 0x4A, 0xFF, 0x10200, NULL);

    v = sub_0202822C(wifi, idx, 3);
    StringTemplate_SetNumber(arg0->unk_0C, 0, v, 4, 1, 1);
    if (v == 1) {
        MessageLoader_GetString(arg0->unk_10, 0x13, arg0->unk_B8);
    } else {
        MessageLoader_GetString(arg0->unk_10, 0x2B, arg0->unk_B8);
    }
    StringTemplate_Format(arg0->unk_0C, arg0->unk_C0, arg0->unk_B8);
    x = 0x78 - Font_CalcMaxLineWidth(0, arg0->unk_C0, 0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C0, x, 0x5C, 0xFF, 0x10200, NULL);

    MessageLoader_GetString(arg0->unk_10, 0x14, arg0->unk_C0);
    Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C0, 0, 0x71, 0xFF, 0x10200, NULL);

    v = sub_0202822C(wifi, idx, 6);
    if (v != 0) {
        StringTemplate_SetNumber(arg0->unk_0C, 2, v, 2, 1, 1);
        v = sub_0202822C(wifi, idx, 4);
        StringTemplate_SetNumber(arg0->unk_0C, 0, v, 4, 1, 1);
        v = sub_0202822C(wifi, idx, 5);
        StringTemplate_SetMonthName(arg0->unk_0C, 1, v);
        v = sub_0202822C(wifi, idx, 6);
        StringTemplate_SetNumber(arg0->unk_0C, 2, v, 2, 1, 1);
        MessageLoader_GetString(arg0->unk_10, 0x15, arg0->unk_B8);
        StringTemplate_Format(arg0->unk_0C, arg0->unk_C0, arg0->unk_B8);
        x = 0x78 - Font_CalcMaxLineWidth(0, arg0->unk_C0, 0);
        Text_AddPrinterWithParamsAndColor(&arg0->unk_348, 0, arg0->unk_C0, x, 0x81, 0xFF, 0x10200, NULL);
    }
    Window_CopyToVRAM(&arg0->unk_348);
    Heap_Free(profile);
    arg0->unk_3B0 = 0x15;
    StartScreenFade(0, 1, 1, 0, 6, 1, 0x34);
    return arg1;
}
