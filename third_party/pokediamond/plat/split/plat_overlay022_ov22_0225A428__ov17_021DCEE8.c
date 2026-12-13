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

void ov22_0225A560(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A610(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A628(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3);

s32 ov22_0225A660(UnkStruct_ov22_0225A428 *param0, int param1, int param2, int param3);

void ov22_0225A6A0(UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6B8(UnkStruct_ov22_0225A428 *param0, int param1);

int ov22_0225A6C4(const UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6CC(UnkStruct_ov22_0225A428 *param0, int param1);

BOOL ov22_0225A6D4(const UnkStruct_ov22_0225A428 *param0);

void ov22_0225A6E0(UnkStruct_ov22_022597BC *param0, BgConfig *param1);

void ov22_0225A718(BgConfig *param0, const Options *options);

void ov22_0225A748(Window **param0, BgConfig *param1, int param2, int param3, int param4, int param5, int param6, BOOL param7);

void ov22_0225A7B8(UnkStruct_ov22_022597BC *param0);

void ov22_0225A7C0(Window *param0);

s32 ov22_0225A7CC(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6);

s32 ov22_0225A814(Window *param0, int param1, int param2, int param3, int param4, int param5, u32 param6, String **param7);

s32 ov22_0225A860(Window *window, enum NarcID narcID, int bankID, int param3, int param4, int param5, TextColor param6, u32 param7);

s32 ov22_0225A8B4(Window *param0, enum NarcID narcID, int bankID, int param3, int param4, int param5, u32 param6, u32 param7, String **param8);

void ov22_0225A914(UnkStruct_ov22_0225A914 *param0, SpriteList *param1, SpriteResourceCollection **param2, int param3);

void ov22_0225A9C8(UnkStruct_ov22_0225A914 *param0, int param1)
{
    int v0;

    if (param0->unk_60 < param1) {
        for (v0 = param0->unk_60; v0 < param1; v0++) {
            Sprite_SetAnim(param0->unk_10[v0], 0);
        }
    } else if (param0->unk_60 > param1) {
        for (v0 = param0->unk_60 - 1; v0 >= param1; v0--) {
            Sprite_SetAnim(param0->unk_10[v0], 1);
        }
    }

    param0->unk_60 = param1;
}

void ov22_0225AA10(UnkStruct_ov22_0225A914 *param0, SpriteResourceCollection **param1)
{
    int v0;

    for (v0 = 0; v0 < 20; v0++) {
        Sprite_Delete(param0->unk_10[v0]);
    }

    ov22_0225AAC0(param0->unk_00, param1);
}

void ov22_0225AA34(SpriteResource **param0, SpriteResourceCollection **param1, int param2, enum NarcID narcID, int param4, int param5, int param6, int param7, int param8, int param9)
{
    param0[0] = SpriteResourceCollection_AddTiles(param1[0], narcID, param4, 0, param9 + param4, NNS_G2D_VRAM_TYPE_2DSUB, param2);

    SpriteTransfer_RequestCharAtEnd(param0[0]);
    SpriteResource_ReleaseData(param0[0]);

    param0[1] = SpriteResourceCollection_AddPalette(param1[1], narcID, param5, 0, param9 + param5, NNS_G2D_VRAM_TYPE_2DSUB, param8, param2);

    SpriteTransfer_RequestPlttFreeSpace(param0[1]);
    SpriteResource_ReleaseData(param0[1]);

    param0[2] = SpriteResourceCollection_Add(param1[2], narcID, param6, 0, param9 + param6, 2, param2);
    param0[3] = SpriteResourceCollection_Add(param1[3], narcID, param7, 0, param9 + param7, 3, param2);
}

void ov22_0225AAC0(SpriteResource **param0, SpriteResourceCollection **param1)
{
    SpriteTransfer_ResetCharTransfer(param0[0]);
    SpriteTransfer_ResetPlttTransfer(param0[1]);
    SpriteResourceCollection_Remove(param1[0], param0[0]);
    SpriteResourceCollection_Remove(param1[1], param0[1]);
    SpriteResourceCollection_Remove(param1[2], param0[2]);
    SpriteResourceCollection_Remove(param1[3], param0[3]);
}

void ov22_0225AAF4(SpriteResource **param0, SpriteResourceCollection **param1, SpriteResourcesHeader *param2, int param3)
{
    SpriteResourcesHeader_Init(param2, SpriteResource_GetID(param0[0]), SpriteResource_GetID(param0[1]), SpriteResource_GetID(param0[2]), SpriteResource_GetID(param0[3]), 0xffffffff, 0xffffffff, 0, param3, param1[0], param1[1], param1[2], param1[3], NULL, NULL);
}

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
