#include "global.h"
#include "pokeathlon/pokeathlon.h"

#include "overlay_96_ov96hurdle_work.h"

void ov96_021E8228(PokeathlonCourseData *data, u32 participant, u32 slot, s32 kind, s32 value);

u32 ov96_022079B8(VecFx32 *vel);

s32 ov96_02207A34(PokeathlonCourseData *data, Ov96HurdleRunner *arg1, Ov96HurdleRunner *arg2);

s32 ov96_02207A34(PokeathlonCourseData *data, Ov96HurdleRunner *arg1, Ov96HurdleRunner *arg2) {
    s32 speed2;
    s32 speed1;
    u8 slot;
    Ov96HurdleRunner *target;
    Ov96HurdleRunner *slow;
    Ov96HurdleRunner *fast;
    u32 value;
    speed1 = VEC_Mag(&arg1->vel);
    speed2 = VEC_Mag(&arg2->vel);
    if (speed1 > speed2) {
        fast = arg1;
        slow = arg2;
    } else if (speed1 < speed2) {
        fast = arg2;
        slow = arg1;
    } else {
        return 0;
    }
    if (fast->unk_B0 != slow->unk_B0) {
        return 0;
    }
    if (fast->unk_B0 != ov96_022079B8(&fast->vel)) {
        return 0;
    }
    if (fast->unk_A6 == 1) {
        return 0;
    }
    if (slow->unk_AA >= 2) {
        slow->unk_AA -= 2;
        value = fast->unk_AA + 2;
        target = fast;
    } else {
        fast->unk_AA += slow->unk_AA;
        value = 0;
        target = slow;
    }
    target->unk_AA = value;
    if (fast->unk_AA > 9) {
        fast->unk_AA = 9;
    }
    slow->unk_A6 = 1;
    ov96_021E8228(data, (u8)slow->unk_98, slow->unk_B1, 1, 1);
    slot = slow->unk_B1;
    slow->unk_A2 = slow->mons[slot].jump + VEC_Mag(&fast->vel) / 4096;
    {
        VecFx32 sp4 = { 0 };
        VEC_MultAdd((s32)(4096.0f * fast->mons[fast->unk_B1].skill), &fast->vel, &sp4, &slow->vel);
        fast->vel = sp4;
    }
    fast->active = 0x12;
    slow->active = 6;
    return 1;
}
