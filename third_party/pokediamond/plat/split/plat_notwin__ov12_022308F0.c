#include <nitro.h>
#include "bg_window.h"
#include "graphics.h"
#include "palette.h"
#include "../notwin/ov12_02230A98.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

struct Options;
int Options_Frame(const struct Options *options);
u32 GetMessageBoxPaletteNARCMember(u32 messageBoxFrame);
void LoadMessageBoxGraphics(BgConfig *bgConfig, u8 bgLayer, u16 tileOffset, u8 palOffset, u8 messageBoxFrame, u32 heapID);
void ov12_0223E734(UnkStruct_ov12_02230A98 *param0);

/* Platinum ov17_0223E3xx (acting/dance contest BG setup); 45 = D/P contest BG narc, 38 = D/P winframe narc */
void ov12_022308F0(UnkStruct_ov12_02230A98 *param0)
{
    int v0;

    Graphics_LoadTilesToBgLayer(45, 13, param0->unk_14.unk_60, 3, 0, 0, 1, HEAP_ID_23);
    GfGfxLoader_LoadScrnData(45, 14, param0->unk_14.unk_60, 3, 0, 0, 1, HEAP_ID_23);

    PaletteData_LoadBufferFromFileStart(param0->unk_14.unk_90, 45, 31, HEAP_ID_23, PLTTBUF_MAIN_BG, 0, 0);
    PaletteData_LoadBufferFromFileStart(param0->unk_14.unk_90, 45, 35, HEAP_ID_23, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(13));

    v0 = Options_Frame(param0->unk_00->unk_1988);
    LoadMessageBoxGraphics(param0->unk_14.unk_60, 1, 1, 15, v0, HEAP_ID_23);
    PaletteData_LoadBufferFromFileStart(param0->unk_14.unk_90, 38, GetMessageBoxPaletteNARCMember(v0), HEAP_ID_23, PLTTBUF_MAIN_BG, PALETTE_SIZE_BYTES, PLTT_DEST(14));
    ov12_0223E734(param0);

    {
        u16 *v4;

        v4 = PaletteData_GetUnfadedBuffer(param0->unk_14.unk_90, 0);
        MI_CpuCopy16(v4, param0->unk_110C, 0x200);
    }
}
