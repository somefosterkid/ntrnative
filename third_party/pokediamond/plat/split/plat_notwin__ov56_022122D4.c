/* ov56_022122D4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "nitro/hw/ARM9/ioreg_G2.h"
#include "nitro/hw/ARM9/ioreg_G2S.h"

extern const GraphicsModes ov56_02216330;
extern const BgTemplate ov56_02216368;
extern const BgTemplate ov56_02216384;
extern const BgTemplate ov56_022163A0;
extern const BgTemplate ov56_022163BC;
extern const BgTemplate ov56_022163D8;

void ov56_022122D4(BgConfig *bgConfig)
{
    GraphicsModes graphicsModes = ov56_02216330;
    SetAllGraphicsModes(&graphicsModes);

    BgTemplate bgTemplate0 = ov56_02216368;
    Bg_InitFromTemplate(bgConfig, 0, &bgTemplate0, 0);
    Bg_ClearTilesRange(0, 0x20, 0, HEAP_ID_54);
    Bg_ClearTilemap(bgConfig, 0);

    BgTemplate bgTemplate1 = ov56_02216384;
    Bg_InitFromTemplate(bgConfig, 1, &bgTemplate1, 0);
    Bg_ClearTilesRange(1, 0x20, 0, HEAP_ID_54);
    Bg_ClearTilemap(bgConfig, 1);

    BgTemplate bgTemplate2 = ov56_022163A0;
    Bg_InitFromTemplate(bgConfig, 2, &bgTemplate2, 0);
    Bg_ClearTilesRange(2, 0x20, 0, HEAP_ID_54);
    Bg_ClearTilemap(bgConfig, 2);

    BgTemplate bgTemplate3 = ov56_022163BC;
    Bg_InitFromTemplate(bgConfig, 3, &bgTemplate3, 0);
    Bg_ClearTilesRange(3, 0x20, 0, HEAP_ID_54);
    Bg_ClearTilemap(bgConfig, 3);

    BgTemplate bgTemplate4 = ov56_022163D8;
    Bg_InitFromTemplate(bgConfig, 4, &bgTemplate4, 0);
    Bg_ClearTilemap(bgConfig, 4);
    Bg_ClearTilesRange(0, 0x20, 0, HEAP_ID_54);
    Bg_ClearTilesRange(4, 0x20, 0, HEAP_ID_54);

    Bg_SetPriority(0, 3);
    Bg_SetPriority(1, 2);
    Bg_SetPriority(3, 1);
    Bg_SetPriority(2, 0);

    reg_G2_BLDCNT = 0;
    reg_G2S_DB_BLDCNT = 0;
}
