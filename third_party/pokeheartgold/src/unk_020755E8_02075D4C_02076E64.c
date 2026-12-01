#include "global.h"
#include "constants/heap.h"
#include "bg_window.h"
#include "evolution_data.h"
#include "filesystem.h"
#include "gf_gfx_loader.h"
#include "gf_gfx_planes.h"
#include "options.h"
#include "palette.h"
#include "render_window.h"
#include "system.h"

#if defined(SDK_PORT) || defined(NONMATCHING)
// asm-only on the DS (asm/unk_020755E8_02075D4C_02076E64.s); this typed body is the PC build's.
typedef struct EvolutionBgTemplates {
    BgTemplate a[3];
} EvolutionBgTemplates;

extern const GraphicsBanks _020FFF34;
extern const GraphicsModes _020FFED8;
extern const EvolutionBgTemplates _020FFF90;
extern const EvolutionBgTemplates _020FFFE4;

void sub_0200EB80(BgConfig *bgConfig, u8 bgLayer, u16 bgBaseTile, u8 withTile, u8 messageBoxFrame, u32 heapID);
void sub_02077270(void *data);
void sub_02076E64(EvolutionData *evolutionData, BgConfig *bgConfig);

void sub_02076E64(EvolutionData *evolutionData, BgConfig *bgConfig) {
    GraphicsBanks banks;
    GraphicsModes graphicsModes;
    EvolutionBgTemplates mainTemplates;
    EvolutionBgTemplates subTemplates;
    NARC *narc;
    int frame;

    GfGfx_DisableEngineAPlanes();
    banks = _020FFF34;
    GfGfx_SetBanks(&banks);
    MI_CpuClear32((void *)HW_BG_VRAM, 0x06080000 - 0x06000000);
    MI_CpuClear32((void *)HW_DB_BG_VRAM, 0x06220000 - 0x06200000);
    MI_CpuClear32((void *)HW_OBJ_VRAM, 0x06440000 - 0x06400000);
    MI_CpuClear32((void *)HW_DB_OBJ_VRAM, 0x06620000 - 0x06600000);
    graphicsModes = _020FFED8;
    SetBothScreensModesAndDisable(&graphicsModes);
    mainTemplates = _020FFF90;
    InitBgFromTemplate(bgConfig, GF_BG_LYR_MAIN_1, &mainTemplates.a[0], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_MAIN_1);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_MAIN_2, &mainTemplates.a[1], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_MAIN_2);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_MAIN_3, &mainTemplates.a[2], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_MAIN_3);
    G2_SetBG0Priority(1);
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_BG0, 1);
    subTemplates = _020FFFE4;
    InitBgFromTemplate(bgConfig, GF_BG_LYR_SUB_0, &subTemplates.a[0], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_SUB_0);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_SUB_1, &subTemplates.a[1], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_SUB_1);
    InitBgFromTemplate(bgConfig, GF_BG_LYR_SUB_2, &subTemplates.a[2], GF_BG_TYPE_TEXT);
    BgClearTilemapBufferAndCommit(bgConfig, GF_BG_LYR_SUB_2);
    frame = Options_GetFrame(evolutionData->options);
    sub_0200EB80(bgConfig, GF_BG_LYR_MAIN_1, 1, 10, frame, evolutionData->heapID);
    GfGfxLoader_LoadCharData(NARC_a_1_1_5, 0, bgConfig, GF_BG_LYR_MAIN_3, 0, 0, TRUE, evolutionData->heapID);
    GfGfxLoader_LoadScrnData(NARC_a_1_1_5, 1, bgConfig, GF_BG_LYR_MAIN_3, 0, 0, TRUE, evolutionData->heapID);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_a_1_1_5, 8, evolutionData->heapID, PLTTBUF_MAIN_BG, 2 * 16 * sizeof(u16), 0 * 16);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_a_0_3_8, sub_0200E640(frame), evolutionData->heapID, PLTTBUF_MAIN_BG, 16 * sizeof(u16), 10 * 16);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_graphic_font, 8, evolutionData->heapID, PLTTBUF_MAIN_BG, 16 * sizeof(u16), 11 * 16);
    sub_0200E398(evolutionData->bgConfig, GF_BG_LYR_MAIN_2, 1, 0, evolutionData->heapID);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_a_0_3_8, sub_0200E3D8(), evolutionData->heapID, PLTTBUF_MAIN_BG, 16 * sizeof(u16), 8 * 16);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_a_2_3_7, 0, evolutionData->heapID, PLTTBUF_SUB_BG, 0xA0, 0);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_a_2_3_7, 0xF, evolutionData->heapID, PLTTBUF_SUB_BG, 0x20, 0x90);
    PaletteData_LoadNarc(evolutionData->paletteData, NARC_graphic_font, 9, evolutionData->heapID, PLTTBUF_SUB_BG, 0x20, 0xF0);
    narc = NARC_New(NARC_a_2_3_7, evolutionData->heapID);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 16, bgConfig, GF_BG_LYR_SUB_0, 0, 0, FALSE, evolutionData->heapID);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 17, bgConfig, GF_BG_LYR_SUB_0, 0, 0, FALSE, evolutionData->heapID);
    GfGfxLoader_LoadCharDataFromOpenNarc(narc, 1, bgConfig, GF_BG_LYR_SUB_1, 0, 0, FALSE, evolutionData->heapID);
    GfGfxLoader_LoadScrnDataFromOpenNarc(narc, 10, bgConfig, GF_BG_LYR_SUB_1, 0, 0, FALSE, evolutionData->heapID);
    NARC_Delete(narc);
    ToggleBgLayer(GF_BG_LYR_SUB_1, 0);
    ToggleBgLayer(GF_BG_LYR_SUB_2, 0);
    GX_SetVisibleWnd(GX_WNDMASK_W0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, 0);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_OBJ, 0);
    evolutionData->windowLeft = 0;
    evolutionData->windowTop = 0;
    evolutionData->windowRight = 255;
    evolutionData->windowBottom = 160;
    GfGfx_BothDispOn();
    GfGfx_EngineATogglePlanes(GX_PLANEMASK_OBJ, 1);
    GfGfx_EngineBTogglePlanes(GX_PLANEMASK_OBJ, 1);
    Main_SetVBlankIntrCB(sub_02077270, evolutionData);
}
#endif
