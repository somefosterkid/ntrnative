#include "pch/global_pch.h"
#define BgConfig_New BgConfig_Alloc
#define Bg_InitFromTemplate InitBgFromTemplate
#define GXLayers_SetBanks GfGfx_SetBanks
#define Graphics_LoadPaletteWithSrcOffset GfGfxLoader_GXLoadPalWithSrcOffset
#define SetAllGraphicsModes SetBothScreensModesAndDisable
#include "../notwin/ov84_end_credits.h"

#include "nitro/gx.h"

#include "bg_window.h"
#include "graphics.h"
#include "gx_layers.h"

extern const GXBanks ov84_021DA68C;
extern const GraphicsModes ov84_021DA650;
extern const BgTemplate ov84_021DA670;


static inline void EndCredits_SetupWindows(void)
{
    G2_BlendNone();
    G2S_BlendNone();

    G2_SetWnd0Position(0, 94, 255, 192);
    G2_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);

    G2S_SetWnd0Position(0, 0, 255, 24);
    G2S_SetWnd0InsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);
    G2S_SetWndOutsidePlane(GX_WND_PLANEMASK_BG0 | GX_WND_PLANEMASK_BG1 | GX_WND_PLANEMASK_BG2 | GX_WND_PLANEMASK_BG3 | GX_WND_PLANEMASK_OBJ, TRUE);

    GX_SetVisibleWnd(GX_WNDMASK_W0);
    GXS_SetVisibleWnd(GX_WNDMASK_W0);
}

void ov84_021D7968(DpEndCreditsApp *app)
{
    app->bgConfig = BgConfig_New(75);

    GXLayers_SetBanks(&ov84_021DA68C);
    GX_SetDispSelect(GX_DISP_SELECT_SUB_MAIN);
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    SetAllGraphicsModes(&ov84_021DA650);

    Bg_InitFromTemplate(app->bgConfig, BG_LAYER_MAIN_1, &ov84_021DA670, 0);
    Bg_InitFromTemplate(app->bgConfig, BG_LAYER_SUB_1, &ov84_021DA670, 0);

    Graphics_LoadPaletteWithSrcOffset(127, 66, PAL_LOAD_MAIN_BG, 0, 0, 0x20, 75);
    Graphics_LoadPaletteWithSrcOffset(127, 66, PAL_LOAD_SUB_BG, 0, 0, 0x20, 75);

    EndCredits_SetupWindows();
}

