#include "global.h"

#include "error_handling.h"
#include "math_util.h"
#include "overlay_96_arena_cpu.h"
#include "overlay_96_sprite_res_man.h"

// Asm-only on the DS (asm/overlay_96_021F30F8_021F350C.s); this body is for the port.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021EB06C(Ov96SpriteSetElem *elem, s32 x, s32 y, s32 *outX, s32 *outY);
s32 ov96_021F3B04(s32 x, s32 y, s16 *outX, s16 *outY);

void ov96_021F350C(Ov96ArenaCpu *cpu, s32 idx, s32 arg2) {
    Ov96ArenaCpuCell *all[25];
    Ov96ArenaCpuCell *best[25];
    Ov96ArenaCpuItem items[4];
    Ov96ArenaCpuCell *nearC[9];
    Ov96ArenaCpuCell *farC[16];
    s16 cy;
    s16 cx;
    s32 px, py, pr;
    s32 gx, gy;
    s32 tx, ty;
    s32 nNear;
    s32 nFar;
    s32 i;
    s32 n;
    Ov96ArenaCpuMon *mon;
    Ov96ArenaCpuCell *pick;
    VecFx32 *target;

    mon = &cpu->mons[idx];
    if (*mon->state == 0) {
        return;
    }
    if (mon->target == NULL) {
        GF_AssertFail();
        return;
    }
    if (cpu->unk_4B4[cpu->unk_4E8] < 3 && (s32)LCRandom() % 100 < 30) {
        cpu->unk_4B4[cpu->unk_4E8]++;
        return;
    }
    for (i = 0; i < 12; i++) {
        if (*cpu->mons[i].state != 0) {
            ov96_021EAF78(cpu->mons[i].spr, cpu->mons[i].pos->x, cpu->mons[i].pos->y, &px, &py, &pr);
            cpu->mons[i].cell = ov96_021F38FC(px / 0x1000, py / 0x1000);
        } else {
            cpu->mons[i].cell = -1;
        }
    }
    ov96_021EB06C(mon->spr, mon->pos->x / 0x1000, mon->pos->y / 0x1000, &gx, &gy);
    mon->cell = ov96_021F38FC(gx, gy);
    ov96_021F333C(arg2, items);
    for (i = 0; i < 4; i++) {
        if (items[i].radius > 0) {
            cpu->itemCells[i] = ov96_021F38FC(items[i].x, items[i].y);
        } else {
            cpu->itemCells[i] = -1;
        }
    }
    if (ov96_021F3B04(gx, gy, &cx, &cy) == 0) {
        GF_AssertFail();
    }
    nNear = 0;
    nFar = 0;
    for (i = 0; i < 25; i++) {
        Ov96ArenaCpuCell *c = &cpu->cells[i];
        s32 dx, dy;

        c->idx = i;
        c->x = (i % 5 - 2) + cx;
        c->y = (i / 5 - 2) + cy;
        if (c->x < 0 || c->y < 0 || c->x >= 7 || c->y >= 5) {
            c->valid = FALSE;
        } else {
            c->valid = TRUE;
        }
        dx = c->x - cx;
        dy = c->y - cy;
        all[i] = c;
        if (dx >= -1 && dx <= 1 && dy >= -1 && dy <= 1) {
            nearC[nNear++] = c;
        } else {
            farC[nFar++] = c;
        }
    }
    if (nNear != 9) {
        GF_AssertFail();
    }
    if (nFar != 16) {
        GF_AssertFail();
    }
    ov96_021F380C(9, nearC);
    nearC[4]->px = gx;
    nearC[4]->py = gy;
    ov96_021F3888(cpu, 9, items, mon, nearC);
    n = ov96_021F3B38(9, nearC, best);
    if (best[0]->score >= 3) {
        pick = best[(u8)((s32)LCRandom() % n)];
        ov96_021EB0A4(mon->spr, pick->px, pick->py, &tx, &ty);
        target = mon->target;
        target->x = tx << 12;
        target->y = ty << 12;
        target->z = 0;
        return;
    }
    ov96_021F380C(16, farC);
    ov96_021F3888(cpu, 25, items, mon, all);
    n = ov96_021F3B38(25, all, best);
    pick = best[(u8)((s32)LCRandom() % n)];
    ov96_021EB0A4(mon->spr, pick->px, pick->py, &tx, &ty);
    target = mon->target;
    target->x = tx << 12;
    target->y = ty << 12;
    target->z = 0;
}
#endif
