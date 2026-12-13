#include "overlay022/ov22_02259C58.h"

#include <nitro.h>
#include <string.h>

#include "constants/narc.h"

#include "struct_decls/struct_02012744_decl.h"
#include "struct_defs/struct_020127E8.h"

#include "overlay022/funcptr_ov22_02259D78.h"
#include "overlay022/ov22_02255094.h"
#include "overlay022/struct_ov22_02259C58.h"
#include "overlay022/struct_ov22_02259C58_1.h"
#include "overlay022/struct_ov22_02259C9C.h"
#include "overlay022/struct_ov22_02259D2C.h"
#include "overlay022/struct_ov22_0225A0E4.h"
#include "overlay022/struct_ov22_0225A154.h"

#include "bg_window.h"
#include "char_transfer.h"
#include "error_handling.h"
#include "font.h"
#include "message.h"
#include "pltt_transfer.h"
#include "sound_playback.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"
#include "sprite_util.h"
#include "string_gf.h"
#include "text.h"
#include "touch_screen.h"
#include "touch_screen_actions.h"
#include "unk_02012744.h"

void ov22_02259D94(UnkStruct_ov22_02259C58 *param0, void *param1);
void ov22_0225A0E4(UnkStruct_ov22_02259C58 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, int param3, int param4, int param5, int param6);
void ov22_0225A154(UnkStruct_ov22_0225A154 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, const UnkStruct_02012744 *param3, const Window *param4, int param5, int param6, int param7, int param8);
void ov22_0225A200(TouchScreenHitTable *hitTable, int param1, int param2, int param3, int param4, int param5);
void ov22_0225A218(UnkStruct_ov22_0225A0E4 *param0);
void ov22_0225A2A8(UnkStruct_ov22_0225A0E4 *param0);
Window *ov22_0225A348(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, u32 param2, u32 param3, int param4, int param5);
void ov22_0225A3D0(Window *param0);
void ov22_0225A2D0(UnkStruct_ov22_02259C58 *param0, int param1);
void ov22_0225A338(UnkStruct_ov22_02259C58 *param0, int param1, int param2, int param3);
void ov22_0225A2F4(UnkStruct_ov22_0225A154 *param0, int param1);
void ov22_0225A3DC(UnkStruct_ov22_02259C58 *param0, int param1, int param2);
void ov22_0225A418(UnkStruct_ov22_0225A154 *param0, int param1, int param2);
void ov22_0225A02C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov22_02259C58(UnkStruct_ov22_02259C58 *param0, UnkStruct_ov22_02259C58_1 *param1)
{
    GF_ASSERT(param0);
    GF_ASSERT(param1);

    param0->unk_00 = SpriteList_AddAffine(param1->unk_00);
    GF_ASSERT(param0->unk_00);

    param0->unk_04 = param1->unk_0C;
    param0->unk_08 = param1->unk_08;

    if (param1->unk_04) {
        param0->unk_0C = param1->unk_04;
    } else {
        param0->unk_0C = ov22_02259D94;
    }
}

void ov22_02259C9C(UnkStruct_ov22_0225A154 *param0, UnkStruct_ov22_02259C9C *param1)
{
    UnkStruct_020127E8 v0;

    ov22_02259C58(&param0->unk_00, &param1->unk_00);

    v0.unk_00 = param1->unk_14;
    v0.unk_04 = param1->unk_10;
    v0.unk_08 = param1->unk_00.unk_00->list;
    v0.unk_0C = param1->unk_18;
    v0.unk_10 = param0->unk_00.unk_00;
    v0.unk_14 = param1->unk_24;
    v0.unk_18 = param1->unk_1C;
    v0.unk_1C = param1->unk_20;
    v0.unk_20 = 0;
    v0.unk_24 = 0;
    v0.unk_28 = param1->unk_00.unk_00->vramType;
    v0.heapID = param1->unk_00.unk_00->heapID;

    param0->unk_10 = sub_020127E8(&v0);
}

void ov22_02259CE8(UnkStruct_ov22_02259C58 *param0)
{
    Sprite_Delete(param0->unk_00);
    memset(param0, 0, sizeof(UnkStruct_ov22_02259C58));
}

void ov22_02259D00(UnkStruct_ov22_0225A154 *param0)
{
    ov22_02259CE8(&param0->unk_00);
    sub_02012870(param0->unk_10);
    memset(param0, 0, sizeof(UnkStruct_ov22_0225A154));
}

void ov22_02259D1C(UnkStruct_ov22_02259C58 *param0, int param1)
{
    if (param1 == param0->unk_04) {
        param0->unk_0C(param0, param0->unk_08);
    }
}

void ov22_02259D2C(UnkStruct_ov22_02259D2C *param0, int param1, int param2)
{
    int v0;
    UnkStruct_ov22_02259C58 *v1;

    for (v0 = 2; v0 <= 3; v0++) {
        v1 = param0->unk_00 + v0;

        if (v0 != param1) {
            ov22_02259DA4(v1);
        } else {
            if (param2 == 0) {
                ov22_02259DB0(v1);

                Sound_PlayEffect(SEQ_SE_DP_PASO_sseq);
            } else if (param2 == 2) {
                ov22_02259D98(v1);
            } else {
                ov22_02259DB0(v1);
            }
        }
    }
}

void ov22_02259D78(UnkStruct_ov22_02259C58 *param0, UnkFuncPtr_ov22_02259D78 param1, void *param2, int param3)
{
    GF_ASSERT(param0);

    param0->unk_04 = param3;
    param0->unk_08 = param2;
    param0->unk_0C = param1;
}

void ov22_02259D94(UnkStruct_ov22_02259C58 *param0, void *param1)
{
    return;
}

void ov22_02259D98(UnkStruct_ov22_02259C58 *param0)
{
    Sprite_SetAnimFrame(param0->unk_00, 2);
}

void ov22_02259DA4(UnkStruct_ov22_02259C58 *param0)
{
    Sprite_SetAnimFrame(param0->unk_00, 0);
}

void ov22_02259DB0(UnkStruct_ov22_02259C58 *param0)
{
    Sprite_SetAnimFrame(param0->unk_00, 1);
}

void ov22_02259DBC(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1);

void ov22_02259F24(UnkStruct_ov22_02259D2C *param0, UnkStruct_ov22_0225A0E4 *param1);

void ov22_02259F88(UnkStruct_ov22_02259D2C *param0);

void ov22_02259FA0(UnkStruct_ov22_02259D2C *param0);

void ov22_02259FC4(UnkStruct_ov22_02259D2C *param0, int param1, int param2);

void ov22_02259FF4(UnkStruct_ov22_02259D2C *param0, int param1, UnkFuncPtr_ov22_02259D78 param2, void *param3, int param4);

void ov22_0225A02C(u32 param0, enum TouchScreenButtonState param1, void *param2);

void ov22_0225A0E4(UnkStruct_ov22_02259C58 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, int param3, int param4, int param5, int param6);

void ov22_0225A154(UnkStruct_ov22_0225A154 *param0, int param1, UnkStruct_ov22_0225A0E4 *param2, const UnkStruct_02012744 *param3, const Window *param4, int param5, int param6, int param7, int param8);

void ov22_0225A200(TouchScreenHitTable *hitTable, int param1, int param2, int param3, int param4, int param5);

void ov22_0225A218(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225A2A8(UnkStruct_ov22_0225A0E4 *param0);

void ov22_0225A2D0(UnkStruct_ov22_02259C58 *param0, int param1);

void ov22_0225A2F4(UnkStruct_ov22_0225A154 *param0, int param1);

void ov22_0225A338(UnkStruct_ov22_02259C58 *param0, int param1, int param2, int param3);

Window *ov22_0225A348(UnkStruct_ov22_0225A0E4 *param0, enum NarcID narcID, u32 bankID, u32 param3, int param4, int param5);

void ov22_0225A3D0(Window *param0);

void ov22_0225A3DC(UnkStruct_ov22_02259C58 *param0, int param1, int param2);

void ov22_0225A418(UnkStruct_ov22_0225A154 *param0, int param1, int param2);
