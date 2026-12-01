#include "global.h"
#include "sprite.h"
#include "overlay_96_ov96_hud.h"
#include "overlay_96_ov96_sprite_mgr.h"

extern u32 ov96_0221BFF4[];

void ov96_021F3E60(void *param_1);

void ov96_021F3E60(void *param_1) {
    u32 *p;
    s32 i;
    u32 arr[2];

    arr[0] = ov96_0221BFF4[2];
    arr[1] = ov96_0221BFF4[3];
    p = arr;
    for (i = 0; i < 2; i++) {
        ov96_021EB2BC(param_1, 0x5d, 9, *p, 2);
        ov96_021EB2F4(param_1, 0x5d, 6, *p, 2, 1);
        ov96_021EB334(param_1, 0x5d, 10, *p);
        ov96_021EB36C(param_1, 0x5d, 10, *p);
        p++;
    }
}

#if defined(SDK_PORT) || defined(NONMATCHING)
void ov96_021F440C(Ov96SpriteMgr *mgr, Ov96Hud *hud);

void ov96_021F3EC0(Ov96SpriteMgr *mgr, Ov96Hud *hud) {
    VecFx32 pos;
    u32 resIds[2];
    u32 groups[2];
    struct Sprite *sprite;
    int i;

    resIds[0] = ov96_0221BFF4[4];
    resIds[1] = ov96_0221BFF4[5];
    groups[0] = ov96_0221BFF4[6];
    groups[1] = ov96_0221BFF4[7];
    for (i = 0; i < 2; i++) {
        ov96_021EB408(mgr, 3, 2, (u8)resIds[i], (u8)groups[i]);
    }
    for (i = 0; i < 2; i++) {
        hud->sub.objs[i] = ov96_021EB4F4(mgr, (u8)resIds[i], (u8)groups[i]);
        sprite = ov96_021EB5B8(hud->sub.objs[i]);
        Sprite_SetDrawPriority(sprite, 2);
        pos.z = 0;
        pos.x = (i * 0x80 + 0x40) << 12;
        pos.y = 0x260000;
        Sprite_SetMatrix(sprite, &pos);
        ov96_021EB52C(hud->sub.objs[i], 1, 0);
    }
    ov96_021F440C(mgr, hud);
}
#endif
