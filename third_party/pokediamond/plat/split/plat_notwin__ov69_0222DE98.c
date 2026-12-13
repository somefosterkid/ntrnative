/* ov69_0222DE98: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "cutscenes/hall_of_fame_dp.h"
#include "graphics.h"
#include "gx_layers.h"
#include "nnsys/g2d/g2d_OAM.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_util.h"

void ov69_0222DF0C(HallOfFameMan *hallOfFameMan, NNSG2dCellDataBank *cellBank, NNSG2dAnimBankData *animBank);

void ov69_0222DE98(HallOfFameMan *hallOfFameMan) {
    NNSG2dCellDataBank *cellBank;
    NNSG2dAnimBankData *animBank;

    NNS_G2dInitOamManagerModule();
    RenderOam_Init(0, 0x80, 0, 0x20, 0, 0x80, 0, 0x20, HEAP_ID_63);
    hallOfFameMan->spriteList = SpriteList_InitRendering(0x40, &hallOfFameMan->g2dRenderer, HEAP_ID_63);
    hallOfFameMan->cellBankBuffer = Graphics_GetCellBank(27, 41, FALSE, &cellBank, HEAP_ID_63);
    hallOfFameMan->animBankBuffer = Graphics_GetAnimBank(27, 42, FALSE, &animBank, HEAP_ID_63);
    ov69_0222DF0C(hallOfFameMan, cellBank, animBank);
    GXLayers_EngineAToggleLayers(0x10U, 1U);
}
