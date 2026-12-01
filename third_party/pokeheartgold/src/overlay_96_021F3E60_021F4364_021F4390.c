#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "error_handling.h"
#include "sprite.h"
#include "overlay_96_ov96_hud.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021F4390(Ov96Hud *hud, s32 param_2, u32 param_3);

void ov96_021F4390(Ov96Hud *hud, s32 param_2, u32 param_3) {
    Sprite *sprite;
    s32 seq;

    switch (param_3) {
    case 1:
        seq = 0x15;
        seq = 0x12;
        break;
    case 2:
        seq = 0x13;
        break;
    case 3:
        seq = 0x14;
        break;
    case 4:
        seq = 0x15;
        break;
    default:
        GF_AssertFail();
        seq = 0x12;
        break;
    }
    ov96_021EB52C(hud->sub.rankObjs[hud->order[param_2]], 1, 1);
    sprite = ov96_021EB5B8(hud->sub.rankObjs[hud->order[param_2]]);
    Sprite_SetAnimCtrlSeq(sprite, seq);
}
#else


void ov96_021F4390(u8 *param_1, s32 param_2, u32 param_3);

void ov96_021F4390(u8 *param_1, s32 param_2, u32 param_3) {
    Sprite *sprite;
    s32 seq;
    s32 iVar1;
    switch (param_3) {
    case 1:
        seq = 0x15;
        seq = 0x12;
        break;

    case 2:
        seq = 0x13;
        break;

    case 3:
        seq = 0x14;
        break;

    case 4:
        seq = 0x15;
        break;

    default:
        GF_AssertFail();
        seq = 0x12;
        break;
    }

    iVar1 = 4;
    iVar1 = ((u32)(*((u8 *)((param_1 + param_2) + 0x170)))) * iVar1;
    ov96_021EB52C(*((struct Ov96Obj **)((param_1 + 0x140) + iVar1)), 1, 1);
    sprite = ov96_021EB5B8(*((struct Ov96Obj **)((param_1 + 0x140) + iVar1)));
    Sprite_SetAnimCtrlSeq(sprite, seq);
    return;
}
#endif
