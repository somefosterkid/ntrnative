#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "sprite.h"
#include "sprite_system.h"
#include "overlay_96_unk_struct_ov96_0220_b9_a8.h"

s32 ov96_0220B940(void *, s32);

s32 ov96_0220B95C(void *);

s32 ov96_0220B988(void *);

s32 ov96_0220B9A8(void *);

void ov96_0220BD38(UnkStruct_ov96_0220B9A8 *);

s32 ov96_0220C680(void *);

s32 ov96_0220D2AC(void *, u32, int);

extern void *ov96_0221E5A4;

void ov96_0220B528(UnkStruct_ov96_0220B9A8 *arg0, s32 arg1);

void ov96_0220B528(UnkStruct_ov96_0220B9A8 *arg0, s32 arg1) {
    s16 sp0[2];
    NNSG2dAnimController *temp_r0_2;
    u32 temp_r0;
    void *temp_r5;
    if (arg0 == 0L) {
        GF_AssertFail();
    }
    temp_r0 = arg0->mode;
    switch (temp_r0) {
    case 0:
        ov96_0220B940(arg0, arg1);
        break;

    case 1:
        ov96_0220B95C(arg0);
        break;

    case 2:
        ov96_0220B988(arg0);
        break;

    case 3:
        ov96_0220B9A8(arg0);
        break;

    default:
        GF_AssertFail();
        break;
    }

    ov96_0221E5A4 = ov96_0221E5A4 + 1;
    if (arg1 == 0) {
        ov96_0220C680(arg0);
    }
    ov96_0220BD38(arg0);
    ov96_0220D2AC(&arg0->slots[0].raw, arg0->cnt40, (u8)arg0->sel);
    arg0->cnt40++;
    if (ManagedSprite_IsAnimated(arg0->sprites[0]) != 0) {
        temp_r0_2 = (NNSG2dAnimController *)Sprite_GetCellAnim((arg0->sprites[0])->sprite);
        temp_r5 = NNS_G2dGetAnimCtrlCurrentElement(temp_r0_2);
        if (temp_r0_2->bActive == 0) {
            GF_AssertFail();
        }
        ManagedSprite_GetPositionXY(arg0->sprites[0], &sp0[1], &sp0[0]);
        sp0[1] = (s16)((sp0[1]) + (*((s16 *)(((u8 *)temp_r5) + 4))));
        sp0[0] = (sp0[0]) + (*((s16 *)(((u8 *)temp_r5) + 6)));
        ManagedSprite_SetPositionXY(arg0->sprites[1], sp0[1], sp0[0]);
        sp0[0] = (sp0[0]) - 0x18;
        ManagedSprite_SetPositionXY(arg0->sprites[2], sp0[1], sp0[0]);
    }
}

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_021E8228.c (tools/pokehg_abi.py)
void ov96_021E8228(PokeathlonCourseData *, u32, u32, s32, s32);
#else
void ov96_021E8228(PokeathlonCourseData *, u8, u8, s32, s32);
#endif

s32 ov96_0220C578(void *, s32);

s32 ov96_0220C714(void *, s32, s32);

#if defined(SDK_PORT) || defined(NONMATCHING) // as defined in src/overlay_96_0220C9CC_0220D07C_0220D33C.c (tools/pokehg_abi.py)
s32 ov96_0220D33C(u32, u32);
#else
s32 ov96_0220D33C(u32, u16);
#endif

void ov96_0220B634(UnkStruct_ov96_0220B9A8 *p, s32 arg1, u8 arg2);

void ov96_0220B634(UnkStruct_ov96_0220B9A8 *p, s32 arg1, u8 arg2) {
    s32 sp4;
    Ov96HudSlot *slot;

    sp4 = arg2;
    ov96_0221E5A4 = 0;
    if (p->mode == 2) {
        GF_AssertFail();
    }
    if (p->mode == 1) {
        slot = &p->slots[p->sel];
        slot->f.val = ov96_0220D33C(slot->f.val, p->phase);
        if (slot->f.val == 0) {
            ov96_0220C578(p, 2);
            return;
        }
    }
    if (p->flag == 0) {
        ov96_0220C714(p, arg1, sp4);
    }
    ManagedSprite_SetAnim(p->sprites[0], 2);
    ov96_021E8228(p->course, ov96_021E5F24(p->course), p->sel, 4, 1);
    ov96_0220C578(p, 1);
}
