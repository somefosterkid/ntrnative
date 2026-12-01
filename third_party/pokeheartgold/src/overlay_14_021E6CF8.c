#include "global.h"

#include "party.h"
#include "pokemon_types_def.h"
#include "overlay_14_move_owner.h"
#include "overlay_14_unk_struct_ov14_boxapp.h"
#include "overlay_14_unk_struct_ov14_boxsys.h"

s32 ov14_021E690C(UnkStruct_ov14_boxapp *arg0, u32 arg1, u32 arg2);
void ov14_021E6B48(UnkStruct_ov14_boxapp *arg0, MoveEntry *arg1);
void ov14_021E6CC8(UnkStruct_ov14_boxapp *arg0, s32 arg1, s32 arg2);
u32 ov14_021E6070(UnkStruct_ov14_boxapp *arg0, s32 arg1, s32 attr, void *ptr);

void ov14_021E6CF8(UnkStruct_ov14_boxapp *arg0, u32 arg1, u32 arg2);

void ov14_021E6CF8(UnkStruct_ov14_boxapp *arg0, u32 arg1, u32 arg2) {
    MoveSet *set;
    u32 i;
    MoveEntry *e;
    s32 count;
    u32 sp;

    set = arg0->sys->unk_C;
    arg0->sys->unk_40C4 = 1;
    e = set->e;
    for (i = 0; i < 7; i++) {
        e->idx = 0;
        e->arg = 0;
        e->active = 0;
        e++;
    }
    set->unk_EC = arg2;
    if (arg2 == 0xFF || arg1 == arg2 || ov14_021E690C(arg0, arg1, arg2) == 0) {
        set->from = 0xFF;
        set->to = 0xFF;
        set->e[0].idx = arg1;
        set->e[0].arg = arg1;
        set->e[0].active = 1;
        ov14_021E6B48(arg0, set->e);
        return;
    }
    set->from = arg1;
    set->to = arg2;
    count = Party_GetCount(arg0->party);
    if (arg2 & 0x80) {
        if (arg1 < 0x1E) {
            set->e[0].idx = arg1;
            set->e[0].arg = arg2;
            set->e[0].active = 1;
            ov14_021E6B48(arg0, set->e);
            arg0->sys->unk_40C4 = 0;
            return;
        }
        sp = arg1 - 0x1E;
        for (i = sp + 1; i < 6; i++) {
            set->e[i].idx = i + 0x1E;
            set->e[i].arg = i + 0x1D;
            set->e[i].active = 1;
            ov14_021E6B48(arg0, &set->e[i]);
        }
        set->e[sp].idx = arg1;
        set->e[sp].arg = arg2;
        set->e[sp].active = 1;
        ov14_021E6B48(arg0, &set->e[sp]);
        arg0->sys->unk_40C4 = 0;
        return;
    }
    if (arg1 < 0x1E) {
        if (arg2 < 0x1E) {
            ov14_021E6CC8(arg0, arg1, arg2);
        } else if (arg2 - 0x1E < count) {
            ov14_021E6CC8(arg0, arg1, arg2);
        } else {
            ov14_021E6CC8(arg0, arg1, count + 0x1E);
        }
        return;
    }
    if (arg2 < 0x1E) {
        if (ov14_021E6070(arg0, arg2, 0xAC, NULL) != 0) {
            ov14_021E6CC8(arg0, arg1, arg2);
            return;
        }
        sp = arg1 - 0x1E;
        for (i = sp + 1; i < count; i++) {
            set->e[i].idx = i + 0x1E;
            set->e[i].arg = i + 0x1D;
            set->e[i].active = 1;
            ov14_021E6B48(arg0, &set->e[i]);
        }
        set->e[sp].idx = arg1;
        set->e[sp].arg = arg2;
        set->e[sp].active = 1;
        ov14_021E6B48(arg0, &set->e[sp]);
        set->e[count].idx = arg2;
        set->e[count].arg = count + 0x1D;
        set->e[count].active = 1;
        ov14_021E6B48(arg0, &set->e[count]);
        return;
    }
    if (arg2 - 0x1E < count) {
        ov14_021E6CC8(arg0, arg1, arg2);
        return;
    }
    sp = arg1 - 0x1E;
    for (i = sp + 1; i < count; i++) {
        set->e[i].idx = i + 0x1E;
        set->e[i].arg = i + 0x1D;
        set->e[i].active = 1;
        ov14_021E6B48(arg0, &set->e[i]);
    }
    set->e[sp].idx = arg1;
    set->e[sp].arg = count + 0x1D;
    set->e[sp].active = 1;
    ov14_021E6B48(arg0, &set->e[sp]);
}
