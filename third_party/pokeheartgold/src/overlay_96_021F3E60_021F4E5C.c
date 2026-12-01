#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "sprite.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4504(Ov96HudSub *param_1, u32 param_2, u32 param_3);
void ov96_021F4E5C(Ov96HudSub *param_1, u32 param_2);

void ov96_021F4E5C(Ov96HudSub *param_1, u32 param_2) {
    Sprite *sprite;
    VecFx32 VStack_18;

    ov96_021F4504(param_1, 0, param_2);
    sprite = ov96_021EB5B8(param_1->objs[0]);
    VStack_18.x = 0x80000;
    VStack_18.y = 0x1d8000;
    VStack_18.z = 0;
    Sprite_SetMatrix(sprite, &VStack_18);
    ov96_021EB52C(param_1->objs[0], 1, 1);
}
