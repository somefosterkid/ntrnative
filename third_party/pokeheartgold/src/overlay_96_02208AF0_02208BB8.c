#include "global.h"

#include "math_util.h"
#include "overlay_96_hurdle_cpu.h"
#include "overlay_96_ov96hurdle_work.h"

// Asm-only on the DS (asm/overlay_96_02208AF0.s); this body is for the port (handover rp31-0001: the m2c copy in
// port/nonmatching walked the CPU brain and the runner records at DS offsets and read the runner's sprite elem as a
// 4-byte pointer at runner + idx * 4, cut to 32 bits on the host: SIGSEGV in ov96_021EB0A4).
// Scores the 48 cells around CPU runner idx (slots +7, other runners -3, hurdles -2, hurdles2 +2, off-field -100,
// row / column biases by the runner's position and unk_AA) and, for a CPU runner, steers it to a random best cell.
#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021EB03C(void *elem, s32 x, s32 y, s32 *outX, s32 *outY);
void ov96_021EB0A4(void *elem, s32 x, s32 y, s32 *outX, s32 *outY);

void ov96_02208BB8(Ov96HurdleCpu *cpu, u8 idx) {
    Ov96HurdleCpuRunner spRunners[4];
    Ov96HurdleCpuRunner *self;
    Ov96HurdleRunner *runner;
    Ov96HurdleCpuCell *cell;
    Ov96HurdleCpuCell *ret;
    Ov96HurdleSlot *slot;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;
    s32 i;
    s32 k;
    s32 j;
    s32 col;
    s32 row;

    runner = cpu->runners[idx].runner;
    if (runner->unk_AB != 0 || runner->unk_A6 == 1 || runner->active != 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        Ov96HurdleRunner *o;

        spRunners[i] = cpu->runners[i];
        o = spRunners[i].runner;
        ov96_021EB0A4(o->unk_00[o->unk_B1], o->pos.x / 4096, o->pos.y / 4096, &sp34, &sp30);
        ov96_021EB03C(o->unk_00[o->unk_B1], sp34 << 12, sp30 << 12, &sp2C, &sp28);
        spRunners[i].x = sp2C / 4096;
        spRunners[i].y = sp28 / 4096;
    }
    self = &spRunners[idx];
    for (i = 0; i < 48; i++) {
        cpu->cells[i].idx = i;
        col = (i % 6) * 32;
        cpu->cells[i].x = self->x - 0x50 + col;
        row = (i / 6) * 32;
        cpu->cells[i].y = self->y - 0x30 + row;
        cpu->cells[i].px = self->x - 0x60 + col + LCRandom() % 32;
        cpu->cells[i].py = self->y - 0x80 + row + LCRandom() % 32;
    }
    for (i = 0; i < 48; i++) {
        cpu->cells[i].score = 0;
    }
    for (j = 0; j < 2; j++) {
        for (k = 0; k < 4; k++) {
            cpu->cells[(u8)(k + 19)].score += 2;
        }
    }
    for (i = 0, cell = cpu->cells; i < 48; i++) {
        slot = cpu->slots;
        for (k = 0; k < 5; k++) {
            if (slot->unk_0 != 0 && ov96_022090A8(cell, slot->pt.x, slot->pt.y) != 0) {
                cell->score += 7;
            }
            slot++;
        }
        for (k = 0; k < 4; k++) {
            if (k != idx && ov96_022090A8(cell, spRunners[k].x, spRunners[k].y) != 0) {
                cell->score -= 3;
            }
        }
        for (k = 0; k < 20; k++) {
            if (cpu->hurdles[k].active == 0) {
                break;
            }
            if (ov96_022090A8(cell, cpu->hurdles[k].x, cpu->hurdles[k].y) != 0) {
                cell->score -= 2;
            }
        }
        for (k = 0; k < 10; k++) {
            if (cpu->hurdles2[k].active == 0) {
                break;
            }
            if (ov96_022090A8(cell, cpu->hurdles2[k].x, cpu->hurdles2[k].y) != 0) {
                cell->score += 2;
            }
        }
        if (ov96_022090D8(cell) == 0) {
            cell->score -= 100;
        }
        cell++;
    }
    if ((u16)(runner->pos.y / 4096) > 0x100) {
        for (k = 0; k < 6; k++) {
            cpu->cells[30 + k].score += 3;
        }
    } else if ((u16)(runner->pos.y / 4096) < 0x100) {
        for (k = 0; k < 6; k++) {
            cpu->cells[k].score += 3;
        }
    }
    if (runner->unk_AA != 0) {
        for (k = 0; k < 6; k++) {
            cpu->cells[30 + k].score += runner->unk_AA;
        }
        if ((u16)(runner->pos.x / 4096) > 0x100) {
            for (k = 0; k < 3; k++) {
                cpu->cells[30 + k].score += 2;
            }
        } else if ((u16)(runner->pos.x / 4096) < 0x100) {
            for (k = 0; k < 3; k++) {
                cpu->cells[33 + k].score += 2;
            }
        }
    }
    ret = ov96_02208FB8(cpu);
    if (idx >= cpu->count) {
        ov96_021EB0A4(self->runner->unk_00[self->runner->unk_B1], self->x, self->y, &sp24, &sp20);
        runner->tgtA.x = sp24 << 12;
        runner->tgtA.y = sp20 << 12;
        runner->tgtA.z = 0;
        runner->tgtB.x = ret->px << 12;
        runner->tgtB.y = ret->py << 12;
        runner->tgtB.z = 0;
        runner->unk_A5 = 1;
    }
}
#endif
