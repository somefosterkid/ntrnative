#include "global.h"

#include "sprite_system.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_021EAC5C(Ov96SpriteSetElem *elem, int animId);

void ov96_0220BFB4(UnkStruct_ov96_0220BE28 *p, s32 anim);

s32 ov96_0220C768(ManagedSprite *, s32, s32);

void ov96_0220C8B8(ManagedSprite *, s32, s32);

void ov96_0220C004(UnkStruct_ov96_0220BE28 *arg0, Ov96PowerRaceEntry *arg1);

void ov96_0220C004(UnkStruct_ov96_0220BE28 *arg0, Ov96PowerRaceEntry *arg1) {
    u32 temp_r1;
    u32 temp_r1_2;
    if (arg1->hit) {
        ManagedSprite_SetAnimNoRestart(arg0->sprites[3], 0x10);
        ManagedSprite_SetDrawFlag(arg0->sprites[3], 1);
    } else {
        temp_r1 = arg1->power;
        if (temp_r1 >= 0x32U) {
            ov96_0220C8B8(arg0->sprites[3], (u16)temp_r1, 0);
        } else {
            ManagedSprite_SetDrawFlag(arg0->sprites[3], 0);
        }
    }
    temp_r1_2 = arg1->count;
    if (temp_r1_2 == 0) {
        ov96_0220BFB4(arg0, 0x1A);
        ManagedSprite_SetDrawFlag(arg0->sprites[3], 0);
        ov96_021EAC5C(arg0->elems[arg0->cur], 0xC);
        return;
    }
    if (ov96_0220C768(arg0->sprites[2], temp_r1_2 << 0xC, arg0->w10[arg0->cur] << 0xC) != 0) {
        ov96_0220BFB4(arg0, 0x18);
        ov96_021EAC5C(arg0->elems[arg0->cur], 0);
        return;
    }
    if (arg1->hit) {
        ov96_021EAC5C(arg0->elems[arg0->cur], 8);
        return;
    }
    ManagedSprite_SetDrawFlag(arg0->sprites[2], 0);
    ov96_021EAC5C(arg0->elems[arg0->cur], 4);
}
