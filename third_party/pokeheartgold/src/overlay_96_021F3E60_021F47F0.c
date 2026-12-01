#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021F4700(Ov96HudSub *arg0, s32 arg1);
s32 ov96_021F4724(Ov96HudSub *);
s32 ov96_021F47F0(Ov96HudSub *arg0, s32 arg1);

s32 ov96_021F47F0(Ov96HudSub *arg0, s32 arg1) {
    if (ov96_021F4700(arg0, arg1) != 0) {
        ov96_021F4724(arg0);
        return 1;
    }
    return 0;
}

void ov96_021F4EF8(Ov96HudSub *, BgConfig *);
void ov96_021F4A9C(Ov96Hud *hud);
void ov96_021F480C(Ov96HudSub *arg0, BgConfig *arg1);

void ov96_021F480C(Ov96HudSub *arg0, BgConfig *bgConfig) {
    u8 v1;
    u8 v2;
    NNSG2dScreenData *v0;

    GfGfx_EngineBTogglePlanes(1U, 1U);
    v1 = 0;
    do {
        ov96_021EB52C(arg0->unk_BC[v1], 1, 1);
        v1 += 1;
    } while ((u32)v1 < 2U);
    v2 = 0;
    do {
        ov96_021EB52C(arg0->playerObjs[v2], 1, 1);
        v2 += 1;
    } while ((u32)v2 < 4U);
    v0 = arg0->scrn[3];
    BG_LoadScreenTilemapData(bgConfig, 6U, v0->rawData, v0->szByte);
    ov96_021F4EF8(arg0, bgConfig);
    BgTilemapRectChangePalette(bgConfig, 6U, 0U, 0U, 0x20U, 0x18U, 3U);
    ScheduleBgTilemapBufferTransfer(bgConfig, 6U);
    arg0->onUpdate = ov96_021F4A9C;
    arg0->mode = 1;
    arg0->active = 1;
}

s32 ov96_021F4E5C(Ov96HudSub *, s32);
void ov96_021F4AE0(Ov96Hud *hud);
void ov96_021F48A8(Ov96HudSub *arg0, BgConfig *arg1, s32 arg2);

void ov96_021F48A8(Ov96HudSub *arg0, BgConfig *bgConfig, s32 arg2) {
    NNSG2dScreenData *v0;

    ov96_021F4E5C(arg0, arg2);
    v0 = arg0->scrn[5];
    BG_LoadScreenTilemapData(bgConfig, 6U, v0->rawData, v0->szByte);
    BgTilemapRectChangePalette(bgConfig, 6U, 0U, 0U, 0x20U, 0x20U, 3U);
    ScheduleBgTilemapBufferTransfer(bgConfig, 6U);
    arg0->onUpdate = ov96_021F4AE0;
    arg0->mode = 2;
    arg0->active = 1;
}

void ov96_021F4CAC(Ov96HudSub *param_1);
void ov96_021F4B34(Ov96Hud *arg0);
void ov96_021F48FC(Ov96HudSub *param_1, BgConfig *param_2);

void ov96_021F48FC(Ov96HudSub *param_1, BgConfig *param_2) {
    MtxFx22 MStack_1c;

    ov96_021F4CAC(param_1);
    MStack_1c._00 = 0x1000;
    MStack_1c._01 = 0;
    MStack_1c._10 = 0;
    MStack_1c._11 = 0x1000;
    OS_WaitVBlankIntr();
    SetBgAffine(param_2, 7, &MStack_1c, 0x80, 0x60);
    BG_LoadScreenTilemapData(param_2, 6, param_1->scrn[4]->rawData, param_1->scrn[4]->szByte);
    BgTilemapRectChangePalette(param_2, 6, 0, 0, 0x20, 0x18, 3);
    ScheduleBgTilemapBufferTransfer(param_2, 6);
    BG_LoadScreenTilemapData(param_2, 7, param_1->scrn[1]->rawData, param_1->scrn[1]->szByte);
    ScheduleBgTilemapBufferTransfer(param_2, 7);
    param_1->onUpdate = ov96_021F4B34;
    param_1->mode = 3;
    param_1->active = 1;
}
