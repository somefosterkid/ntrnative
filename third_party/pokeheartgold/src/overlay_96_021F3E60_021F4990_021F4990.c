#include "global.h"
#include "overlay_96_ov96_sprite_mgr.h"
#include "bg_window.h"
#include "gf_gfx_planes.h"
#include "sprite.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4BB4(Ov96Hud *arg0);
void ov96_021F4990(Ov96HudSub *param_1, BgConfig *param_2);

void ov96_021F4990(Ov96HudSub *param_1, BgConfig *param_2) {
    VecFx32 vec = { 0, 0, 0 };
    MtxFx22 mtx;
    f32 scale;

    vec.x = 0x38000;
    vec.y = 0x290000;
    Sprite_SetMatrix(ov96_021EB5B8(param_1->unk_C4), &vec);
    BG_LoadScreenTilemapData(param_2, 6, param_1->scrn[2]->rawData, param_1->scrn[4]->szByte);
    BgTilemapRectChangePalette(param_2, 6, 0, 0, 0x20, 0x18, 3);
    ScheduleBgTilemapBufferTransfer(param_2, 6);
    BG_LoadScreenTilemapData(param_2, 7, param_1->scrn[0]->rawData, param_1->scrn[0]->szByte);
    ScheduleBgTilemapBufferTransfer(param_2, 7);
    scale = 0.025f;
    mtx._00 = (fx32)(4096.0f * scale);
    mtx._01 = 0;
    mtx._10 = 0;
    mtx._11 = mtx._00;
    OS_WaitVBlankIntr();
    SetBgAffine(param_2, 7, &mtx, 0x80, 0x60);
    GfGfx_EngineBTogglePlanes(8, 1);
    param_1->onUpdate = ov96_021F4BB4;
    param_1->mode = 4;
    param_1->active = 1;
}
