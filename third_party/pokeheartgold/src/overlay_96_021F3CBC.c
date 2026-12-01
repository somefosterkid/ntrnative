#include "global.h"
#include "bg_window.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "heap.h"
#include "overlay_96_ov96_hud.h"

void ov96_021F4EF8(Ov96HudSub *, BgConfig *);
void ov96_021F4FD8(s32, NNSG2dScreenData *);

void ov96_021F3CBC(Ov96Hud *hud);

void ov96_021F3CBC(Ov96Hud *hud) {
    NNSG2dScreenData *ppScrnData;
    void *ptr;

    ptr = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0xD, 0, &ppScrnData, hud->heapId);
    BG_LoadScreenTilemapData(hud->bgConfig, 5U, ppScrnData->rawData, ppScrnData->szByte);
    BgTilemapRectChangePalette(hud->bgConfig, 5U, 0U, 0U, 0x20U, 0x18U, 2U);
    ScheduleBgTilemapBufferTransfer(hud->bgConfig, 5U);
    Heap_Free(ptr);
    hud->scrnBuf[5] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x17, 0, &hud->sub.scrn[0], hud->heapId);
    hud->scrnBuf[6] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x18, 0, &hud->sub.scrn[1], hud->heapId);
    BG_LoadScreenTilemapData(hud->bgConfig, 7U, hud->sub.scrn[0]->rawData, hud->sub.scrn[0]->szByte);
    GfGfx_EngineBTogglePlanes(8U, 0U);
    hud->scrnBuf[0] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x12, 0, &hud->sub.scrn[3], hud->heapId);
    hud->scrnBuf[1] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x13, 0, &hud->sub.scrn[4], hud->heapId);
    hud->scrnBuf[2] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x11, 0, &hud->sub.scrn[2], hud->heapId);
    hud->scrnBuf[3] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x14, 0, &hud->sub.scrn[5], hud->heapId);
    hud->scrnBuf[4] = GfGfxLoader_GetScrnData(NARC_a_1_6_7, 0x10, 0, &hud->sub.scrn[6], hud->heapId);
    ov96_021F4FD8(0x80, hud->sub.scrn[3]);
    ov96_021F4FD8(0x80, hud->sub.scrn[4]);
    ov96_021F4FD8(0x80, hud->sub.scrn[5]);
    ov96_021F4FD8(0x80, hud->sub.scrn[2]);
    ov96_021F4FD8(0x80, hud->sub.scrn[6]);
    BG_LoadScreenTilemapData(hud->bgConfig, 6U, hud->sub.scrn[3]->rawData, hud->sub.scrn[3]->szByte);
    ov96_021F4EF8(&hud->sub, hud->bgConfig);
    BgTilemapRectChangePalette(hud->bgConfig, 6U, 0U, 0U, 0x20U, 0x18U, 3U);
    ScheduleBgTilemapBufferTransfer(hud->bgConfig, 6U);
}

void ov96_021F4484(Ov96Hud *hud);
void ov96_021F3E58(Ov96Hud *hud);

void ov96_021F3E58(Ov96Hud *hud) {
    ov96_021F4484(hud);
}
