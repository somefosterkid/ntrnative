#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "gf_gfx_planes.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021F4700(Ov96HudSub *arg0, s32 arg1);

s32 ov96_021F4700(Ov96HudSub *arg0, s32 arg1) {
    s32 v0;

    v0 = arg0->mode;
    if (v0 == arg1) {
        return 0;
    }
    if (arg1 == 1) {
        return 1;
    }
    if ((arg1 == 2) && (v0 != 1)) {
        return 1;
    }
    return 0;
}

static void ov96_021F4790(Ov96HudSub *arg0);

void ov96_021F4724(Ov96HudSub *arg0);

void ov96_021F4724(Ov96HudSub *arg0) {
    Ov96HudSub *v0;
    s32 v1;

    v1 = 0;
    arg0->active = 0;
    v0 = arg0;
    arg0->timer = 0;
    do {
        ov96_021EB52C(arg0->objs[v1], 1, 0);
        v1 += 1;
    } while (v1 < 2);
    reg_G2S_DB_BLDCNT = 0;
    ov96_021F4790(v0);
    GfGfx_EngineBTogglePlanes(8U, 0U);
    GfGfx_EngineBTogglePlanes(1U, 0U);
    v0->onUpdate = NULL;
    v0->scroll = 0U;
    reg_G2S_DB_BG2OFS = (v0->scroll << 0x10) & 0x01FF0000;
}

static void ov96_021F4790(Ov96HudSub *arg0) {
    u8 v1;
    u8 v2;

    v1 = 0;
    do {
        ov96_021EB52C(arg0->unk_BC[v1], 1, 0);
        v1 += 1;
    } while ((u32)v1 < 2U);
    v2 = 0;
    do {
        ov96_021EB52C(arg0->playerObjs[v2], 1, 0);
        ov96_021EB52C(arg0->rankObjs[v2], 1, 0);
        v2 += 1;
    } while ((u32)v2 < 4U);
    ov96_021EB52C(arg0->unk_C4, 1, 0);
}
