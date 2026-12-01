#include "global.h"

#include "sprite_system.h"
#include "overlay_96_sprite_res_man.h"
#include "overlay_96_unk_struct_ov96_0220_be28.h"

void ov96_0220BFB4(UnkStruct_ov96_0220BE28 *p, s32 anim);

void ov96_0220BFB4(UnkStruct_ov96_0220BE28 *p, s32 anim) {
    s16 x = p->b * 0x40 + 0x48;
    s16 y = 0x28;
    ManagedSprite *spr = p->sprites[2];

    if (ov96_021E8BB0(ov96_021EAA20(p->elems[p->cur]))->isLarge != 0) {
        y -= 0x10;
    }
    ManagedSprite_SetPositionXY(spr, x, y);
    ManagedSprite_SetAnimNoRestart(spr, anim);
    ManagedSprite_SetDrawFlag(spr, 1);
}
