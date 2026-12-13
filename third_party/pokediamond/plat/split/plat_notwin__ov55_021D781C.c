/* ov55_021D781C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "nitro/gx/gx.h"
#include "nitro/hw/ARM9/ioreg_G2.h"
#include "nitro/hw/ARM9/ioreg_G2S.h"

void ov55_021D781C(BgConfig *bgConfig)
{
    {
        GraphicsModes graphicsModes = {
            GX_DISPMODE_GRAPHICS,
            GX_BGMODE_0,
            GX_BGMODE_0,
            GX_BG0_AS_2D
        };

        SetAllGraphicsModes(&graphicsModes);
    }

    {
        BgTemplate bg0 = {
            0, 0, 0x800, 0, 1, 0, 24, 1, 0, 0, 0, 0
        };

        Bg_InitFromTemplate(bgConfig, 0, &bg0, 0);
        Bg_ClearTilesRange(0, 0x20, 0, 52);
        Bg_ClearTilemap(bgConfig, 0);
    }

    {
        BgTemplate bg1 = {
            0, 0, 0x800, 0, 1, 0, 26, 1, 0, 1, 0, 0
        };

        Bg_InitFromTemplate(bgConfig, 1, &bg1, 0);
        Bg_ClearTilesRange(1, 0x20, 0, 52);
        Bg_ClearTilemap(bgConfig, 1);
    }

    {
        BgTemplate bg2 = {
            0, 0, 0x800, 0, 1, 0, 28, 2, 1, 2, 0, 0
        };

        Bg_InitFromTemplate(bgConfig, 2, &bg2, 0);
        Bg_ClearTilesRange(2, 0x20, 0, 52);
        Bg_ClearTilemap(bgConfig, 2);
    }

    {
        BgTemplate bg3 = {
            0, 0, 0x800, 0, 1, 0, 31, 0, 1, 3, 0, 0
        };

        Bg_InitFromTemplate(bgConfig, 3, &bg3, 0);
        Bg_ClearTilesRange(3, 0x20, 0, 52);
        Bg_ClearTilemap(bgConfig, 3);
    }

    {
        BgTemplate bg4 = {
            0, 0, 0x800, 0, 1, 0, 30, 4, 0, 0, 0, 0
        };

        Bg_InitFromTemplate(bgConfig, 4, &bg4, 0);
        Bg_ClearTilemap(bgConfig, 4);
        Bg_ClearTilesRange(0, 0x20, 0, 52);
        Bg_ClearTilesRange(4, 0x20, 0, 52);
    }

    Bg_SetPriority(0, 3);
    Bg_SetPriority(1, 2);
    Bg_SetPriority(3, 1);
    Bg_SetPriority(2, 0);

    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
}
