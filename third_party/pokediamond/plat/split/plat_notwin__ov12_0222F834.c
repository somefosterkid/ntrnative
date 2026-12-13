#include <nitro.h>
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "palette.h"
#include "../notwin/ov12_02230A98.h"
#include "../notwin/ov12_0222F938.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

struct Options;
int Options_Frame(const struct Options *options);
u32 GetMessageBoxPaletteNARCMember(u32 messageBoxFrame);
void LoadMessageBoxGraphics(BgConfig *bgConfig, u8 bgLayer, u16 tileOffset, u8 palOffset, u8 messageBoxFrame, u32 heapID);

/* Platinum ov17_0223D4A8 (D/P: loads by NARC id, no open NARC handle) */
void ov12_0222F834(UnkStruct_ov12_0222F938 *param0)
{
    int v0;

    Graphics_LoadTilesToBgLayer(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 22, param0->unk_30, 3, 0, 0, TRUE, HEAP_ID_22);
    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 21, param0->unk_30, 3, 0, 0, TRUE, HEAP_ID_22);
    Bg_ClearTilemap(param0->unk_30, 1);
    PaletteData_LoadBufferFromFileStart(param0->unk_50, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 34, HEAP_ID_22, PLTTBUF_MAIN_BG, 0, PLTT_DEST(0));
    PaletteData_LoadBufferFromFileStart(param0->unk_50, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 35, HEAP_ID_22, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(13));

    v0 = Options_Frame(param0->unk_00->unk_1988);

    LoadMessageBoxGraphics(param0->unk_30, 1, 1, 15, v0, HEAP_ID_22);
    PaletteData_LoadBufferFromFileStart(param0->unk_50, 38, GetMessageBoxPaletteNARCMember(v0), HEAP_ID_22, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(14));
    Graphics_LoadTilesToBgLayer(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 23, param0->unk_30, 2, 0, 0, 1, HEAP_ID_22);
    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 20, param0->unk_30, 2, 0, 0, 1, HEAP_ID_22);
    PaletteData_LoadBufferFromFileStart(param0->unk_50, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 36, HEAP_ID_22, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(12));
}
