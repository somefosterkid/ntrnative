#include "global.h"

#include "error_handling.h"
#include "math_util.h"
#include "overlay_96_app_0220a87c.h"
#include "pokeathlon/pokeathlon.h"
#include "sprite_system.h"
#include "touchscreen.h"
#include "unk_02005D10.h"
#include "unk_struct_ov96_0220b148.h"

// Asm-only on the DS (asm/overlay_96_02209F8C_0220A910.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
u16 ov96_0220AAEC(Ov96App_0220A87C *work, s32 arg1, s16 arg2, s32 arg3, s32 arg4, s32 *arg5);
void ov96_021E8228(PokeathlonCourseData *course, u32 a, s32 b, s32 c, s32 d);
void ov96_0220B1D8(Ov96App_0220A87C_Slot *slots, u8 a, s16 x, u8 y);
void sub_0200592C(u16 seqID, u16 param_2, s32 param_3);

// unk_17C: low 16 bits tick counter, high 16 bits value; unk_180: bits 0..3 state, bits 4..7 slot count.
#define OV96_0220A87C_CNT(w) (((u32)(w)->unk_180 << 0x18) >> 0x1C)

u16 ov96_0220AAEC(Ov96App_0220A87C *work, s32 arg1, s16 arg2, s32 arg3, s32 arg4, s32 *arg5) {
    u32 touchX;
    u32 touchY;
    s16 x;
    s16 y;
    s16 remain = arg2;
    s32 hits = 0;
    s32 anim;
    s32 total;
    s32 i;

    if (work == NULL) {
        GF_AssertFail();
    }
    if (OV96_0220A87C_CNT(work) == 0) {
        return 0;
    }
    System_GetTouchNewCoords(&touchX, &touchY);
    anim = 7;
    ManagedSprite_SetPositionXY(work->unk_C, (s16)touchX, (s16)touchY);
    if (arg3 != 0 || arg4 != 0) {
        anim = 0x12;
    }
    ManagedSprite_SetAnim(work->unk_C, anim);
    ManagedSprite_SetDrawFlag(work->unk_C, 1);
    if (arg4 != 0) {
        remain += 0x96;
        PlaySE(0x8BB);
    } else if (arg3 != 0) {
        remain += 0xA0;
        PlaySE(0x8BB);
    }
    total = OV96_0220A87C_CNT(work);
    for (i = 0; i < total; i++) {
        UnkStruct_ov96_0220B148 *slot = work->unk_154[total - (i + 1)];
        if (remain <= 0) {
            break;
        }
        slot->unk_8 -= remain;
        if (slot->unk_8 > 0) {
            break;
        }
        work->unk_180 = (work->unk_180 & ~0xF0) | ((OV96_0220A87C_CNT(work) - 1) << 4 & 0xF0);
        {
            u32 hi = (work->unk_17C >> 0x10) + 1;
            if (hi > 0xC8) {
                hi = 0xC8;
            }
            work->unk_17C = (work->unk_17C & 0xFFFF) | (hi << 0x10);
        }
        ManagedSprite_SetAnim(slot->unk_0, 0);
        ManagedSprite_GetPositionXY(slot->unk_0, &x, &y);
        ManagedSprite_SetDrawFlag(slot->unk_4, 0);
        remain = 0 - slot->unk_8;
        hits++;
        ov96_0220B1D8(work->unk_14, 4, x, y);
        ov96_021E8228(work->course, ov96_021E5F24(work->course), arg1, 3, 1);
    }
    if (hits != 0) {
        PlaySE(0x8B9);
    } else {
        PlaySE(0x8B8);
        ManagedSprite_SetPositionXY(work->unk_10, (s16)touchX, (s16)touchY);
        ManagedSprite_SetAnim(work->unk_10, 6);
        ManagedSprite_SetDrawFlag(work->unk_10, 1);
    }
    if (hits == 0) {
        u32 cnt = OV96_0220A87C_CNT(work);
        if (cnt != 0) {
            UnkStruct_ov96_0220B148 *slot = work->unk_154[cnt - 1];
            if (slot->unk_8 <= 0x14) {
                ManagedSprite_SetAnim(slot->unk_0, 3);
            } else if (slot->unk_8 <= 0x3C) {
                ManagedSprite_SetAnim(slot->unk_0, 2);
                PlaySE(0x8B8);
                sub_0200592C(0x8B8, 0xFFFF, 0x40 - (LCRandom() % 128));
            }
        }
    }
    if (hits > 0 && OV96_0220A87C_CNT(work) == 0) {
        *arg5 = 1;
    } else {
        *arg5 = 0;
    }
    return (u16)hits;
}
#endif
