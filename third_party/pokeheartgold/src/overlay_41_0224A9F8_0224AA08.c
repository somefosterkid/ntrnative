#include "global.h"
#include "unk_0200A090.h"

#include "bg_window.h"
#include "options.h"
#include "render_window.h"
#include "overlay_41_sprite_resource_collection.h"
#include "unk_02009D48.h"
#include "overlay_41_unk_struct_ov22_0225A428.h"
#include "overlay_41_unk_struct_ov22_02256BAC.h"

void ov41_0224ACA4(UnkStruct_ov22_022597BC *, BgConfig *);

void ov41_0224ACDC(BgConfig *, const Options *);

void ov41_0224AD0C(Window **, BgConfig *, int, int, int, int, int, BOOL);

void ov41_0224AE24(Window *, u32, u32, u32, u32, u32, u32, u32);

void ov41_0224AED8(UnkStruct_ov22_0225A914 *, SpriteList *, GF_2DGfxResMan **, int, NARC *);

void ov41_0224B118(UnkStruct_ov22_0225AB54 *, SpriteList *, GF_2DGfxResMan **, int, BgConfig *, void *, NARC *);

void ov41_0224AA08(UnkStruct_ov22_0225A428 *param_1, UnkStruct_ov22_02256BAC *param_2, u32 param_3);

void ov41_0224AA08(UnkStruct_ov22_0225A428 *param_1, UnkStruct_ov22_02256BAC *param_2, u32 param_3) {
    u8 bVar1;
    u32 uVar2;
    if ((param_3 & 1) != 0) {
        memset(param_1, 0, sizeof(UnkStruct_ov22_0225A428));
    }
    if ((param_3 & 2) != 0) {
        ov41_0224ACA4(&param_1->unk_00, param_2->unk_00);
    }
    if ((param_3 & 4) != 0) {
        ov41_0224AD0C(&param_1->unk_2C, param_2->unk_00, 2, 0x13, 0x1b, 4, 0x1f, 1);
    }
    if ((param_3 & 8) != 0) {
        ov41_0224AED8(&param_1->unk_38, param_2->unk_04, param_2->unk_08, param_2->unk_10, param_2->unk_24);
    }
    if ((param_3 & 0x10) != 0) {
        ov41_0224B118(&param_1->unk_A0, param_2->unk_04, param_2->unk_08, param_2->unk_1C, param_2->unk_00, param_2->unk_20, param_2->unk_24);
    }
    if ((param_3 & 0x20) != 0) {
        ov41_0224AD0C(&param_1->unk_134, param_2->unk_00, 2, 1, 0x1b, 2, 0x8b, 1);
        FillWindowPixelBuffer(param_1->unk_134, 0xf);
        ov41_0224AE24(param_1->unk_134, 0x1b, param_2->unk_14, 6, 0, 0, 0x1020f, 0xff);
        ov41_0224AE24(param_1->unk_134, 0x1b, param_2->unk_14, param_2->unk_18, 0x48, 0, 0x1020f, 0xff);
        DrawFrameAndWindow2(param_1->unk_134, 0, 1, 1);
    }
    param_1->unk_30 = param_2->unk_04;
    param_1->unk_34 = param_2->unk_08;
    ov41_0224ACDC(param_2->unk_00, param_2->options);
    uVar2 = Options_GetFrame(param_2->options);
    param_1->unk_13C = uVar2;
    bVar1 = Options_GetTextFrameDelay(param_2->options);
    param_1->unk_140 = (u32)bVar1;
    param_1->unk_138 = param_1->unk_138 | param_3;
    return;
}
