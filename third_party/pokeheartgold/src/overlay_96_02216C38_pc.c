#include "global.h"

#include "pokeathlon/pokeathlon.h"

#include "error_handling.h"
#include "sprite.h"
#include "sprite_system.h"
#include "unk_02005D10.h"

#include "overlay_96_ov96_digit_work.h"
#include "overlay_96_ov96_rd_banner.h"
#include "overlay_96_ov96_rd_work.h"
#include "overlay_96_sprite_res_man.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// PC body of the asm-only ov96_02216C38 (the asm unit stays the DS version): per frame, update the 4 banner slots
// of Ov96RdSprites from the 4 six-byte records of Ov96RdBanner.

u32 ov96_02216C00(u8 *param_1, u8 *param_2);
void ov96_02215884(Ov96RdScroll *scroll, s32 param_2, s32 param_3);
void ov96_02216AA4(Ov96RdBannerRec *arg0, Ov96RdSlot *slot, Ov96DigitWork *arg2, PokeathlonCourseData *arg3, u32 arg4);
void ov96_02219770(Ov96DigitWork *work, s32 param_2, s32 param_3);
Ov96RdStats *ov96_0221935C(PokeathlonCourseData *data, u32 a, u32 b);
void ov96_022193CC(u32 param_1, s32 param_2);
u32 ov96_02219794(Ov96DigitWork *work, u32 param_2, u8 param_3);
u32 ov96_02219940(Ov96DigitWork *work, u32 param_2, u8 param_3);
void ov96_0221996C(Ov96DigitWork *digits, u32 idx, u32 param_3, s32 param_4);
void ov96_02218510(Ov96SpriteSetElem *elem, s32 arg1);
void ov96_021EAC5C(Ov96SpriteSetElem *elem, int animId);
void ov96_021EB01C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 flag);
void ov96_021EB06C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 *outX, s32 *outY);
void sub_02006118(u16, u16);

void ov96_02216C38(Ov96RdSprites *sprites, Ov96RdBanner *banner, PokeathlonCourseData *course);

typedef struct Ov96RdSortEntry {
    s8 y;
    Ov96SpriteSetElem *elem;
} Ov96RdSortEntry;

void ov96_02216C38(Ov96RdSprites *sprites, Ov96RdBanner *banner, PokeathlonCourseData *course) {
    Ov96RdWork *work = PokeathlonCourse_GetHeapAllocPtr4(course);
    Ov96DigitWork *digits = sprites->unk_0;
    Ov96RdSortEntry order[4] = { 0 };
    s32 i;

    if (((banner->flags >> 7) & 1) != 0 && sprites->edge == 0) {
        PlaySE(0x8d4);
    }
    sprites->edge = (banner->flags >> 7) & 1;
    for (i = 0; i < 4; i++) {
        Ov96RdBannerRec *rec = &banner->rec[i];
        Ov96RdSlot *slot = &sprites->slots[i];
        s32 ofs = i * 3;
        s32 idx = (u8)(rec->base + ofs);
        BOOL ghost = PokeathlonCourse_GetParticipantCount(course) <= i && ov96_021E5F24(course) == 0;
        BOOL isThree;
        Ov96SpriteSetElem *elem;

        slot->unk_E4_14 = rec->base;
        elem = ov96_021EAA04(work->spriteSet, idx);
        slot->elem = elem;
        if (i == ov96_021E5F24(course)) {
            u32 other1 = (banner->flags >> 8) >> ((u8)((rec->base + 2) % 3 + ofs) << 1) & 3;
            u32 other2 = (banner->flags >> 8) >> ((u8)((rec->base + 1) % 3 + ofs) << 1) & 3;
            ov96_02219770(digits, other1 == 1, other2 == 1);
        }
        if (slot->f23 != 0 && rec->kind != 0) {
            u32 target = rec->target;
            BOOL show = FALSE;

            if ((s32)target <= i) {
                target--;
            }
            if (rec->kind == 1) {
                if (target == ov96_021E5F24(course)) {
                    ov96_02215884(&work->scroll, 4, 10);
                }
                show = TRUE;
                PlaySE(0x8d0);
            } else if (rec->kind == 2) {
                if (target == ov96_021E5F24(course)) {
                    ov96_02215884(&work->scroll, 10, 0xf);
                }
                show = TRUE;
                PlaySE(0x8d2);
            }
            if (show) {
                s32 x1 = banner->rec[target].x;
                s32 y1 = banner->rec[target].y;
                s32 x0 = rec->x;
                s32 y0 = rec->y;
                s32 dx = x0 - x1;
                s32 dy = y0 - y1;
                s16 hx, hy;

                if (dx < 0) {
                    dx = -dx;
                }
                hx = dx / 2;
                if (dy < 0) {
                    dy = -dy;
                }
                hy = dy / 2;
                if (x0 > x1) {
                    x0 = x1;
                }
                if (y0 > y1) {
                    y0 = y1;
                }
                ManagedSprite_SetPositionXYWithSubscreenOffset(slot->sprites[4], hx + x0, hy + y0, 0x1e0000);
                ManagedSprite_ResetSpriteAnimCtrlState(slot->sprites[4]);
                ManagedSprite_SetDrawFlag(slot->sprites[4], 1);
            }
        }
        slot->f23 = rec->kind;
        slot->unk_E4_16 = rec->target;
        ov96_021EAC0C(elem, rec->sub + 1);
        if (rec->anim == 4 && slot->unk_18 != 4) {
            ov96_021EAF60(work->spriteSet, idx, 1, slot->pal[rec->base].gray);
        } else if (slot->unk_18 == 4 && rec->anim != 4) {
            ov96_021EAF60(work->spriteSet, idx, 1, slot->pal[rec->base].normal);
        }
        if (rec->anim == 5 && slot->unk_18 != 5) {
            if (i == ov96_021E5F24(course)) {
                PlaySE_SetPitch(0x8d1, 0x100);
            } else {
                sub_02006118(0x8d5, 0x40);
            }
        } else if (rec->anim == 12 && slot->unk_18 != 12 && ov96_0221935C(course, i & 0xff, rec->base)->k2 != 0) {
            PlaySE(0x8d3);
        }
        if (rec->anim == 6 && slot->unk_18 != 6) {
            ManagedSprite_SetAnimNoRestart(slot->sprites[0], rec->sub + 0xb);
            ManagedSprite_SetDrawFlag(slot->sprites[0], 1);
        } else if ((rec->anim != 6 && slot->unk_18 == 6) || (rec->anim == 7 && slot->unk_18 == 5)) {
            ManagedSprite_SetAnim(slot->sprites[0], rec->sub + 0xf);
            ManagedSprite_SetDrawFlag(slot->sprites[0], 1);
        }
        if (ManagedSprite_IsAnimated(slot->sprites[0]) == 1) {
            ManagedSprite_SetPositionXYWithSubscreenOffset(slot->sprites[0], rec->x, rec->y, 0x1e0000);
        }
        if (rec->anim == 6) {
            ov96_021EAC5C(elem, 0xc);
        }
        if (rec->x == 0 || rec->x == 0xff || rec->y == 0 || rec->y == 0xff) {
            ov96_021EAB38(elem, 0);
            ManagedSprite_SetDrawFlag(slot->sprites[0], 0);
            ManagedSprite_SetDrawFlag(slot->sprites[1], 0);
        } else {
            BOOL moving = rec->mode != 0;
            BOOL three = rec->anim == 3;
            u32 state = (banner->flags >> 8) >> (idx << 1) & 3;

            ManagedSprite_SetPositionXYWithSubscreenOffset(slot->sprites[1], rec->x, rec->y - rec->lift - 0x18, 0x1e0000);
            if (three || moving) {
                state = 0;
            } else if (state == 2) {
                ManagedSprite_SetAnimNoRestart(slot->sprites[1], 1);
                if (IsSEPlaying(0x890) == 0) {
                    PlaySE(0x890);
                }
            } else if (state == 1) {
                ManagedSprite_SetAnimNoRestart(slot->sprites[1], 9);
            }
            ManagedSprite_SetDrawFlag(slot->sprites[1], state != 0);
        }
        ov96_02216AA4(rec, slot, digits, course, i & 0xff);
        isThree = rec->anim == 3;
        if (isThree == TRUE && slot->b20 == 0) {
            slot->b19 = 1;
            slot->fall = 6;
            slot->scale = 0x1000;
            PlaySE(0x89e);
            ov96_0221996C(digits, i & 0xff, rec->base, 1);
            if (i == ov96_021E5F24(course) || ghost) {
                slot->b21 = 1;
            }
        } else if (isThree == FALSE && slot->b20 == 1) {
            ManagedSprite_SetPositionXYWithSubscreenOffset(slot->sprites[3], rec->x, rec->y, 0x1e0000);
            ManagedSprite_SetDrawFlag(slot->sprites[3], 1);
            ManagedSprite_ResetSpriteAnimCtrlState(slot->sprites[3]);
            ov96_022193CC(0x8b6, i == ov96_021E5F24(course));
            ov96_0221996C(digits, i & 0xff, rec->base, 0);
            ov96_021EAB38(elem, 1);
            slot->b19 = 0;
        }
        slot->b20 = isThree;
        ov96_021EB01C(elem, rec->x, rec->y, 1);
        ov96_021EB01C(elem, rec->x, rec->y - rec->lift, 0);
        if (slot->b19 != 0) {
            if (slot->b21 != 0) {
                if (ghost) {
                    if (ov96_02219940(digits, i, slot->unk_E4_14) != 0) {
                        slot->b21 = 0;
                    }
                } else if (ov96_02219794(digits, i, slot->unk_E4_14) != 0) {
                    slot->b21 = 0;
                }
            }
            slot->fall--;
            if (slot->fall < 1) {
                ov96_021EAB38(elem, 0);
            } else {
                s32 sx = rec->x;
                s32 sy = rec->y;
                f32 scale;

                slot->scale -= 0x19a;
                scale = (f32)slot->scale / 4096.0f;
                ov96_021EB10C(elem, scale, scale);
                ov96_021EB06C(elem, sx, sy, &sx, &sy);
                if (sy > 0x9f) {
                    ov96_021EB01C(elem, rec->x, rec->y + (6 - slot->fall) * 4, 1);
                }
            }
        } else {
            f32 scaleY = 1.2f - (f32)((0xa0 - rec->y) * 0xc) / 4096.0f;
            f32 scaleX = scaleY;

            if (rec->anim == 5) {
                u32 n = (u8)slot->unk_E4_0;

                scaleX = scaleY * (0.8 - 0.1 * n);
                if (n < 4) {
                    slot->unk_E4_0 = n + 1;
                }
            }
            if (rec->anim == 8) {
                Ov96RdStats *stats = ov96_0221935C(course, i & 0xff, rec->base);
                u32 n;

                if (slot->unk_E4_0 == 0) {
                    if (stats->k2 == 0) {
                        if (i == ov96_021E5F24(course)) {
                            PlaySE(0x5f3);
                        }
                    } else {
                        PlaySE(0x60a);
                    }
                }
                n = (u8)slot->unk_E4_0;
                scaleY = scaleY * (0.8 - 0.1 * n);
                if (n < 5) {
                    slot->unk_E4_0 = n + 1;
                }
            }
            if (rec->anim == 8 || rec->anim == 5) {
                ov96_02218510(elem, 0);
            } else if (slot->unk_E4_0 != 0) {
                ov96_02218510(elem, 1);
                slot->unk_E4_0 = 0;
            }
            ov96_021EB10C(elem, scaleX, scaleY);
        }
        slot->unk_18 = rec->anim;
    }
    for (i = 0; i < 4; i++) {
        Ov96SpriteSetElem *elem = ov96_021EAA04(work->spriteSet, (u8)(banner->rec[i].base + i * 3));
        s32 sx = banner->rec[i].x;
        s32 sy = banner->rec[i].y;

        ov96_021EB06C(elem, sx, sy, &sx, &sy);
        order[i].y = (s8)sy;
        order[i].elem = elem;
    }
    MATH_QSort(order, 4, sizeof(Ov96RdSortEntry), (MATHCompareFunc)ov96_02216C00, NULL);
    for (i = 0; i < 4; i++) {
        ov96_021EABA8(order[i].elem, i + 7);
    }
}
#endif
