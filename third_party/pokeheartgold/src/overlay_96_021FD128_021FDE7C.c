#include "global.h"

#include "error_handling.h"
#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96_rower_work.h"
#include "overlay_96_sprite_res_man.h"

// Asm-only on the DS (asm/overlay_96_021FD128_021FDE7C.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
u16 ov96_021FF5A8(void *, s32, s32, VecFx32 *, VecFx32 *, VecFx32 *);
u32 ov96_021FF764(void *, Ov96Rower *, VecFx32 *);
void ov96_021E8228(PokeathlonCourseData *, u32, u32, u32, u32);
void ov96_021FE538(void *, void *, Ov96Rower *);

void ov96_021FDE7C(PokeathlonCourseData *param_1) {
    Ov96RowerWork *heap;
    Ov96Rower *p;
    u8 *fp;
    VecFx32 hit;
    VecFx32 oldPos;
    VecFx32 vel;
    VecFx32 zero;
    VecFx32 dir;
    u8 flags[4];
    s32 i;
    s32 k;
    s32 mag;
    s32 lim;
    s32 sVar3;
    u16 uVar1;
    float f;
    float sc;
    fx32 fVar6;
    fx32 fVar7;
    s64 l;

    heap = PokeathlonCourse_GetHeapAllocPtr4(param_1);
    heap->unk63C = 0;
    for (i = 0; i < 4; i++) {
        flags[i] = 0;
        if (heap->rowers[i].unkA9 != 0) {
            ov96_021FE538(param_1, heap, &heap->rowers[i]);
            flags[i] = 1;
        }
    }
    fp = flags;
    for (i = 0, p = heap->rowers; i < 4; i++, p++, fp++) {
        if (*fp != 0) {
            continue;
        }
        oldPos = p->pos;
        VEC_Add(&p->pos, &p->unk8C, &p->pos);
        p->unk0C[p->subIdx] += p->unk8C.x;
        if (p->pos.y < 0x20000) {
            p->pos.y = 0x20000;
        } else if (p->pos.y > 0xa8000) {
            p->pos.y = 0xa8000;
        }
        sVar3 = ov96_021EAF8C(p->unk00[p->subIdx]);
        uVar1 = ov96_021FF5A8(heap, p->unkCC, sVar3, &oldPos, &p->pos, &p->pos);
        p->unkA5 = (u8)(uVar1 >> 8) == 1;
        p->unkCC = (u8)uVar1;
        switch ((u8)uVar1) {
        case 2:
            if (p->unk8C.y > 0) {
                p->unk8C.y *= -1;
            }
            break;
        case 3:
            if (p->unk8C.x < 0) {
                p->unk8C.x *= -1;
            }
            break;
        case 4:
            if (p->unk8C.y < 0) {
                p->unk8C.y *= -1;
            }
            break;
        case 5:
            if (p->unk8C.x > 0) {
                p->unk8C.x *= -1;
            }
            break;
        case 6:
            if (p->unk8C.x > 0) {
                p->unk8C.x *= -1;
            }
            if (p->unk8C.y > 0) {
                p->unk8C.y *= -1;
            }
            break;
        case 7:
            if (p->unk8C.x < 0) {
                p->unk8C.x *= -1;
            }
            if (p->unk8C.y > 0) {
                p->unk8C.y *= -1;
            }
            break;
        case 8:
            if (p->unk8C.x < 0) {
                p->unk8C.x *= -1;
            }
            if (p->unk8C.y < 0) {
                p->unk8C.y *= -1;
            }
            break;
        case 9:
            if (p->unk8C.x > 0) {
                p->unk8C.x *= -1;
            }
            if (p->unk8C.y < 0) {
                p->unk8C.y *= -1;
            }
            break;
        }
        sVar3 = ov96_021FF764(param_1, heap->rowers, &hit);
        if (heap->unk63C == 0 && sVar3 != 0) {
            heap->unk63C = 1;
            heap->unk63E = hit.x / 4096;
            heap->unk63D = hit.y / 4096;
        }
        mag = p->pos.x;
        if ((double)mag >= 4194304.0) {
            p->pos.x = (s32)((double)mag - 4194304.0);
            if (p->unkD1 == 0 && p->unk9C < 0x3c) {
                p->unk9C++;
            }
            if (p->unkA8 < p->unk9C) {
                p->unkA8 = p->unk9C;
            }
            p->unkD1 = 0;
        } else if (mag < 0) {
            p->pos.x = (s32)(4194304.0 + (double)mag);
            if (p->unk9C != 0) {
                p->unk9C--;
            } else if (p->unk9C == 0) {
                p->unkD1 = 1;
            }
        }
        vel = p->unk8C;
        mag = VEC_Mag(&vel);
        if (p->unk9D == 0 && p->unkA5 != 0 && (lim = p->subs[p->subIdx].unk14 * 0x1000, mag > lim)) {
            VEC_Set(&zero, 0, 0, 0);
            dir = p->unk8C;
            VEC_Normalize(&dir, &dir);
            VEC_MultAdd(lim, &dir, &zero, &dir);
            p->unk8C = dir;
            vel = p->unk8C;
            mag = VEC_Mag(&vel);
        }
        if (mag > 0) {
            sc = 1.0f;
            lim = (s32)(sc * 0.4 * 4096.0);
            if (heap->unk3C2 != 0) {
                lim += 0x3000;
            }
            VEC_Normalize(&vel, &vel);
            l = (s64)vel.x * lim;
            vel.x = (l + 0x800) >> 12;
            l = (s64)vel.y * lim;
            vel.y = (l + 0x800) >> 12;
            fVar6 = VEC_Mag(&vel);
            fVar7 = VEC_Mag(&p->unk8C);
            if (fVar7 >= fVar6) {
                VEC_Subtract(&p->unk8C, &vel, &p->unk8C);
            } else {
                p->unk8C.x = 0;
                p->unk8C.y = 0;
            }
        }
        fVar6 = VEC_Mag(&p->unk8C);
        k = p->subs[p->subIdx].unk16;
        if (fVar6 >= (k - 1) * 0x1000) {
            p->unkA2 = 3;
        } else if (fVar6 >= (k - 3) * 0x1000) {
            p->unkA2 = 2;
        } else if (fVar6 == 0) {
            p->unkA2 = 0;
        } else {
            p->unkA2 = 1;
        }
        if (p->unk9D == 0) {
            for (k = 0; k < 3; k++) {
                f = p->subs[k].unk0C;
                if (k == p->subIdx) {
                    if (p->subs[k].unk18 != 2) {
                        switch (p->unkA2) {
                        case 0:
                            f += 0.5;
                            break;
                        case 1:
                        case 2:
                        case 3:
                            f = f - 0.5;
                            break;
                        }
                        if (p->unkA3 != 0) {
                            if (f > 40.0) {
                                f = 40.0f;
                            }
                        } else if (f > p->subs[k].unk10) {
                            f = p->subs[k].unk10;
                        }
                    } else if (p->subs[k].unk18 == 2) {
                        p->unkA4--;
                        if (p->unkA4 == 0) {
                            p->subs[k].unk18 = 1;
                            f = 40.0f;
                        }
                    }
                } else {
                    f += 0.5;
                    if (f > p->subs[k].unk10) {
                        f = p->subs[k].unk10;
                    }
                }
                if (f <= 0.0f) {
                    if (k != p->subIdx) {
                        GF_AssertFail();
                    }
                    p->subs[k].unk0C = 0;
                    if (p->subs[k].unk18 != 2) {
                        p->subs[k].unk18 = 2;
                        p->unkA3 = 1;
                        p->unkA4 = p->subs[k].unk17;
                        ov96_021E8228(param_1, p->unkD0, p->subIdx, 1, 1);
                    }
                } else if (f <= 40.0) {
                    p->subs[k].unk0C = f;
                    p->subs[k].unk18 = 1;
                } else {
                    p->subs[k].unk0C = f;
                    p->subs[k].unk18 = 0;
                }
            }
        }
    }
}
#endif
