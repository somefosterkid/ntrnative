#include "global.h"

#include "error_handling.h"
#include "sprite.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_lane_fx.h"

void ov96_021FB8B4(Ov96LaneAnim *param_1, s32 param_2);

void ov96_021FB8FC(Ov96LaneAnim *param_1, s32 param_2, u32 param_3);

void sub_0200606C(u32, s32);

void sub_020061D0(s32, s32);

extern const u8 ov96_0221C55C[];

extern const u8 ov96_0221C589[];

extern const u8 ov96_0221DC28[];

extern const u8 ov96_0221DC2C[];

void ov96_021FA83C(s32 param_1, Ov96LaneAnim *param_2, f32 *param_3_unused);

void ov96_021FA83C(s32 param_1, Ov96LaneAnim *param_2, f32 *param_3_unused) {
    s32 param_3;
    BOOL bVar1;
    Sprite *pSVar2;
    VecFx32 *pVVar3;
    s32 iVar4;
    s32 iVar5;
    s32 iStack_30;
    s32 iStack_34;
    VecFx32 VStack_20;
    VecFx32 VStack_2c;

    switch (param_2->mode) {
    case 1:
        param_2->frame = param_2->frame + 1;
        iVar4 = param_2->phase;
        switch (iVar4) {
        case 1:
            iVar4 = (s32)((s8 *)(((u8 *)ov96_0221C55C) + (u32)param_2->kind * 9))[param_2->frame - 1];
            iVar5 = param_2->baseY - iVar4;
            if (param_2->kind == 0) {
                ov96_021FB8FC(param_2, 0, param_2->baseY);
                ov96_021EAE4C(param_2->fx, param_2->baseX, iVar5);
            } else {
                ov96_021FB8B4(param_2, iVar4);
                ov96_021EAD88(param_2->fx, param_2->baseX, iVar5, 0);
            }
            if (param_2->frame >= param_2->unk_38) {
                param_2->phase = 2;
                param_2->frame = 0;
                if (param_2->kind == 0) {
                    ov96_021EAB94(param_2->fx, 0);
                }
            }
            break;
        case 2:
            if (param_2->frame >= param_2->unk_3A) {
                param_2->phase = 3;
                param_2->frame = 0;
                if (param_2->kind == 0) {
                    ov96_021EAB94(param_2->fx, 1);
                    sub_0200606C(0x8aa, *(u8 *)(((u8 *)ov96_0221DC2C) + param_1));
                    sub_020061D0(*(u8 *)(param_1 + ((u8 *)ov96_0221DC2C)), (s32) * (s8 *)(param_1 + ((u8 *)ov96_0221DC28)));
                }
            }
            break;
        case 3:
            iVar4 = (s32)((s8 *)(((u8 *)ov96_0221C589) + (u32)param_2->kind * 9))[param_2->frame - 1];
            iVar5 = param_2->baseY - iVar4;
            if (param_2->kind == 0) {
                ov96_021FB8FC(param_2, 1, param_2->baseY);
                ov96_021EAE4C(param_2->fx, param_2->baseX, iVar5);
            } else {
                ov96_021FB8B4(param_2, iVar4);
                ov96_021EAD88(param_2->fx, param_2->baseX, iVar5, 0);
            }
            if (param_2->frame >= param_2->unk_38) {
                param_2->mode = 0;
                param_2->phase = 0;
                param_2->frame = 0;
                ov96_021EAD88(param_2->fx, param_2->baseX, param_2->baseY, 0);
                if (param_2->kind != 0) {
                    sub_0200606C(0x8a8, *(u8 *)(((u8 *)ov96_0221DC2C) + param_1));
                    sub_020061D0(*(u8 *)(param_1 + ((u8 *)ov96_0221DC2C)), (s32) * (s8 *)(param_1 + ((u8 *)ov96_0221DC28)));
                }
                ov96_021FB8B4(param_2, 0);
                param_2->unk_3C = 0;
                param_2->unk_3E = 0;
            } else {
                if ((s32)(u32)param_2->frame < (s32)(param_2->unk_38 - 5)) {
                    param_2->unk_3C = 0;
                }
            }
            break;
        default:
            GF_AssertFail();
            break;
        }
        break;
    case 2:
        param_2->frame = param_2->frame + 1;
        if (param_2->hop == 0) {
            switch (param_2->spin) {
            case 1:
                param_2->spin = 3;
                break;
            case 3:
                param_2->spin = 2;
                break;
            case 2:
                param_2->spin = 4;
                break;
            case 4:
                param_2->spin = 1;
            }
            ov96_021EAC0C(param_2->fx, (u32)param_2->spin);
        }
        param_2->hop = (param_2->hop + 1) % 4;
        if (0x1e < param_2->frame) {
            param_2->frame = 0;
            param_2->mode = 0;
            param_2->phase = 0;
            ov96_021EAC0C(param_2->fx, 1);
        }
        break;
    case 3:
        iVar4 = param_2->jumpY;
        bVar1 = FALSE;
        if (iVar4 < 0x78) {
            param_3 = 1;
            if (0x78 < iVar4 + 1) {
                param_3 = iVar4 + -0x78;
            }
            bVar1 = TRUE;
        } else if (0x78 < iVar4) {
            param_3 = -1;
            if (iVar4 + -1 < 0x78) {
                param_3 = 0x78 - iVar4;
            }
            bVar1 = TRUE;
        }
        if (bVar1) {
            param_2->jumpY = param_2->jumpY + param_3;
            param_2->shadowY = param_2->shadowY + param_3;
            ov96_021EAED4(param_2->fx, 0, param_3, 1, 1);
        }
        break;
    case 0:
        param_2->unk_3C = 0;
        param_2->unk_3E = 0;
        break;
    }
    pSVar2 = ov96_021EB5B8(param_2->obj44);
    pVVar3 = Sprite_GetMatrixPtr(pSVar2);
    VStack_20 = *pVVar3;
    VStack_20.y = param_2->shadowY << 0xc;
    Sprite_SetMatrix(pSVar2, &VStack_20);
    ov96_021EAE9C(param_2->fx, &iStack_30, &iStack_34);
    pSVar2 = ov96_021EB5B8(param_2->obj4C);
    pVVar3 = Sprite_GetMatrixPtr(pSVar2);
    VStack_2c = *pVVar3;
    VStack_2c.y = iStack_34 << 0xc;
    Sprite_SetMatrix(pSVar2, &VStack_2c);
    return;
}
