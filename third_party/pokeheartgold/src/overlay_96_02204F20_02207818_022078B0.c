#include "global.h"

#include "error_handling.h"
#include "overlay_96_ov96hurdle_work.h"
#include "overlay_96_sprite_res_man.h"


u32 ov96_02207990(VecFx32 *pos, VecFx32 *target, s32 radius, s32 range);

s32 ov96_022078B0(Ov96HurdleRing *ring, Ov96HurdleRunner *runner, u8 *out);

// A runner (radius of its current sprite) picks up a ring slot it touches: the slot goes inactive, unk_AA + 1, ring count - 1;
// with unk_AA at 9 the slot stays and *out is set once per touch (slotHit = the runner is on slot i).
s32 ov96_022078B0(Ov96HurdleRing *ring, Ov96HurdleRunner *runner, u8 *out) {
    VecFx32 target;
    VecFx32 *pos;
    u8 *v0;
    s32 i;
    u8 *hit;
    Ov96HurdleSlot *slot;

    i = 0;
    *out = 0;
    v0 = out;
    slot = ring->slots;
    pos = &runner->pos;
loop_1:
    if (slot->unk_0 != 0) {
        target.x = ring->points[slot->value].x << 0xC;
        target.y = ring->points[slot->value].y << 0xC;
        target.z = 0;
        if (ov96_02207990(pos, &target, ov96_021EAF8C(runner->unk_00[runner->unk_B1]) << 0xC, 0x8000) != 0) {
            if (runner->unk_AA >= 9) {
                hit = runner->slotHit;
                if (hit[i] == 0) {
                    *v0 = 1;
                    hit[i] = 1;
                }
                return 0;
            }
            runner->slotHit[i] = 1;
            ring->slots[i].unk_0 = 0;
            runner->unk_AA++;
            if (ring->count == 0) {
                GF_AssertFail();
            }
            ring->count--;
            return 1;
        }
        runner->slotHit[i] = 0;
        goto block_12;
    }
    runner->slotHit[i] = 0;
block_12:
    i += 1;
    slot++;
    if (i >= 5) {
        return 0;
    }
    goto loop_1;
}
