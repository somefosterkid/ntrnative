#include "overlay022/ov22_0225A428.h"

#include <nitro.h>
#include <string.h>

#include "struct_defs/struct_02095C60.h"

#include "overlay022/ov22_022597BC.h"
#include "overlay022/struct_ov22_02256BAC.h"
#include "overlay022/struct_ov22_022597BC.h"
#include "overlay022/struct_ov22_022599A0.h"
#include "overlay022/struct_ov22_0225A428.h"
#include "overlay022/struct_ov22_0225A914.h"
#include "overlay022/struct_ov22_0225AB54.h"
#include "overlay022/struct_ov22_0225AD68.h"
#include "overlay022/struct_ov22_0225AE9C.h"

#include "bg_window.h"
#include "font.h"
#include "game_options.h"
#include "message.h"
#include "narc.h"
#include "render_window.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "sys_task.h"
#include "text.h"
#include "unk_02095AF0.h"

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1);
void ov22_0225A718(BgConfig *param0, const Options *options);
void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7);
void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0);
void ov22_0225A7C0(Window *param0);
s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6);
s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7);
s32 ov22_0225A860(Window *param0, enum NarcID narcID, int param2, int param3, int param4, int param5, TextColor param6, u32 param7);
s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int param2, int param3, int param4, int param5, u32 param6, u32 param7, String **param8);
void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);
void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1);
void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1);
void ov22_0225AB54(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5);
void ov22_0225AC58(UnkStruct_ov22_0225AB54 *param0, SpriteResourceCollection **param1);
void ov22_0225AC8C(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225AD5C(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ACBC(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ACE4(UnkStruct_ov22_0225AB54 *param0);
void ov22_0225ADC0(UnkStruct_ov22_0225AB54 *param0, UnkStruct_ov22_0225AE9C *param1);
void ov22_0225AE9C(UnkStruct_ov22_0225AE9C *param0);
BOOL ov22_0225AF34(const UnkStruct_ov22_0225AE9C *param0);
void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9);
void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1);
void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);
void ov22_0225AD68(UnkStruct_ov22_0225AD68 *param0, fx32 param1, fx32 param2, int param3);
BOOL ov22_0225AD78(UnkStruct_ov22_0225AD68 *param0);

void ov22_0225A428(UnkStruct_ov22_0225A428 *param0, UnkStruct_ov22_02256BAC *param1, int param2);

void ov22_0225A560(UnkStruct_ov22_0225A428 *param0)
{
    if (param0->unk_138 & 2) {
        ov22_0225A7B8(&param0->unk_00);
        param0->unk_138 &= ~2;
    }

    if (param0->unk_138 & 4) {
        ov22_0225A7C0(param0->unk_2C);
        param0->unk_138 &= ~4;
    }

    if (param0->unk_138 & 8) {
        ov22_0225AA10(&param0->unk_38, param0->unk_34);
        param0->unk_138 &= ~8;
    }

    if (param0->unk_138 & 16) {
        ov22_0225AC58(&param0->unk_A0, param0->unk_34);
        param0->unk_138 &= ~16;
    }

    if (param0->unk_138 & 32) {
        ov22_0225A7C0(param0->unk_134);
        param0->unk_138 &= ~32;
    }

    memset(param0, 0, sizeof(UnkStruct_ov22_0225A428));
}

void ov22_0225A610(UnkStruct_ov22_0225A428 *param0)
{
    if (param0->unk_138 & 16) {
        ov22_0225AC8C(&param0->unk_A0);
    }
}

void ov22_0225A628(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3)
{
    GF_ASSERT(param0->unk_138 & 4);
    ov22_0225A7CC(param0->unk_2C, param1, param2, param3, 0, 0, TEXT_SPEED_NO_TRANSFER);
}

s32 ov22_0225A660(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3)
{
    GF_ASSERT(param0->unk_138 & 4);
    return ov22_0225A814(param0->unk_2C, param1, param2, param3, 0, 0, param0->unk_140, &param0->unk_144);
}

void ov22_0225A6A0(UnkStruct_ov22_0225A428 *param0)
{
    String_Free(param0->unk_144);
    param0->unk_144 = NULL;
}

void ov22_0225A6B8(UnkStruct_ov22_0225A428 *param0, int param1)
{
    ov22_0225A9C8(&param0->unk_38, param1);
}

int ov22_0225A6C4(const UnkStruct_ov22_0225A428 *param0)
{
    return param0->unk_A0.unk_1C;
}

void ov22_0225A6CC(UnkStruct_ov22_0225A428 *param0, int param1)
{
    param0->unk_A0.unk_20 = param1;
}

BOOL ov22_0225A6D4(const UnkStruct_ov22_0225A428 *param0)
{
    return ov22_0225AF34(&param0->unk_A0.unk_30);
}

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1)
{
    UnkStruct_ov22_022599A0 v0;

    v0.unk_00 = param1;
    v0.narcID = NARC_INDEX_GRAPHIC__IMAGECLIP;
    v0.unk_08 = 224;
    v0.unk_0C = 225;
    v0.unk_10 = 226;
    v0.unk_14 = 0;
    v0.unk_18 = 0;
    v0.unk_1C = 4;
    v0.unk_20 = 1;
    v0.unk_24 = 0;
    v0.unk_28 = 0;
    v0.heapID = HEAP_ID_14;

    ov22_022597BC(param0, &v0);
}

void ov22_0225A718(BgConfig *param0, const Options *options)
{
    int frame = Options_Frame(options);

    LoadMessageBoxGraphics(param0, BG_LAYER_SUB_1, 1, 1, frame, HEAP_ID_14);
    Font_LoadScreenIndicatorsPalette(PAL_LOAD_SUB_BG, PLTT_OFFSET(2), HEAP_ID_14);
}

void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7)
{
    *param0 = Window_New(HEAP_ID_14, 1);

    Window_Init(*param0);
    Window_Add(param1, *param0, 5, param2, param3, param4, param5, 2, param6);
    Window_FillTilemap(*param0, 15);

    if (param7) {
        Window_DrawMessageBoxWithScrollCursor(*param0, 0, 1, 1);
    }

    Window_CopyToVRAM(*param0);
}

void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0)
{
    ov22_02259804(param0);
}

void ov22_0225A7C0(Window *param0)
{
    Windows_Delete(param0, 1);
}

s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6)
{
    s32 v0;

    Window_FillTilemap(param0, 15);
    v0 = ov22_0225A860(param0, param1, param2, param3, param4, param5, TEXT_COLOR(1, 2, 15), param6);
    Window_DrawMessageBoxWithScrollCursor(param0, 0, 1, 1);

    return v0;
}

s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7)
{
    s32 v0;

    Window_FillTilemap(param0, 15);
    v0 = ov22_0225A8B4(param0, param1, param2, param3, param4, param5, TEXT_COLOR(1, 2, 15), param6, param7);
    Window_DrawMessageBoxWithScrollCursor(param0, 0, 1, 1);

    return v0;
}

s32 ov22_0225A860(Window *window, enum NarcID narcID, int bankID, int param3, int param4, int param5, TextColor param6, u32 param7)
{
    MessageLoader *msgLoader = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, narcID, bankID, HEAP_ID_13);
    GF_ASSERT(msgLoader);

    String *v1 = MessageLoader_GetNewString(msgLoader, param3);
    s32 v2 = Text_AddPrinterWithParamsAndColor(window, FONT_MESSAGE, v1, param4, param5, param7, param6, NULL);

    String_Free(v1);
    MessageLoader_Free(msgLoader);

    return v2;
}

s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int bankID, int param3, int param4, int param5, u32 param6, u32 param7, String **param8)
{
    GF_ASSERT(*param8 == NULL);

    MessageLoader *v0 = MessageLoader_Init(MSG_LOADER_PRELOAD_ENTIRE_BANK, narcID, bankID, HEAP_ID_13);
    GF_ASSERT(v0);
    *param8 = MessageLoader_GetNewString(v0, param3);
    s32 v1 = Text_AddPrinterWithParamsAndColor(param0, FONT_MESSAGE, *param8, param4, param5, param7, param6, NULL);

    MessageLoader_Free(v0);

    return v1;
}

void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);

void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1);

void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1);

void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9);

void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1);

void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3);

void ov22_0225AB54(UnkStruct_ov22_0225AB54 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3, BgConfig *param4, UnkStruct_02095C60 *param5);

void ov22_0225AC58(UnkStruct_ov22_0225AB54 *param0, SpriteResourceCollection **param1);

void ov22_0225AC8C(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225ACBC(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225ACE4(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225AD5C(UnkStruct_ov22_0225AB54 *param0);

void ov22_0225AD68(UnkStruct_ov22_0225AD68 *param0, fx32 param1, fx32 param2, int param3);

BOOL ov22_0225AD78(UnkStruct_ov22_0225AD68 *param0);

void ov22_0225ADC0(UnkStruct_ov22_0225AB54 *param0, UnkStruct_ov22_0225AE9C *param1);

void ov22_0225AE9C(UnkStruct_ov22_0225AE9C *param0);

BOOL ov22_0225AF34(const UnkStruct_ov22_0225AE9C *param0);
