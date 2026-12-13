/* TradeRoom_VBlankCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/trade_room/defs.h"
#include "bg_window.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "graphics.h"
#include "nitro/gx/gx_load.h"
#include "nitro/os/common/interrupt.h"
#include "render_oam.h"
#include "spl_resource.h"
#include "vram_transfer.h"

void TradeRoom_VBlankCallback(void *param)
{
    TradeRoom *tradeRoom = (TradeRoom *)param;

    Bg_RunScheduledUpdates(tradeRoom->bgConfig);

    if (tradeRoom->pendingPreviewLoadSide) {
        int side = tradeRoom->pendingPreviewLoadSide - 1;

        GXS_LoadOBJ(tradeRoom->previewSpritePixelBuf[side], 0 + side * (TILE_SIZE_4BPP * 10 * 10), TILE_SIZE_4BPP * 10 * 10);
        Graphics_LoadPalette(tradeRoom->previewSpriteTemplate[side].narcID, tradeRoom->previewSpriteTemplate[side].palette, 5, TILE_SIZE_4BPP * (2 + side), 32, HEAP_ID_TRADE_ROOM);

        tradeRoom->pendingPreviewLoadSide = 0;
    }

    VramTransfer_Process();
    RenderOam_Transfer();

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
