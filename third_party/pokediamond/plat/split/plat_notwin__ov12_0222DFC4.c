/* ov12_0222DFC4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "constants/narc.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "palette.h"

#include "../notwin/ov12_0222DFC4.h"

s32 ov12_0222DF30(void *, s32, s32);
extern u8 ov12_022451D0[];
u32 GfGfxLoader_LoadCharData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BgConfig *bgConfig, u32 bgLayer, u32 tileStart, u32 size, BOOL isCompressed, enum HeapID heapID);
void GfGfxLoader_LoadScrnData(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, enum HeapID heapID);
u16 *PaletteData_GetFadedBuf(PaletteData *palette, enum PaletteBufferID bufferID);
u16 *PaletteData_GetUnfadedBuf(PaletteData *palette, enum PaletteBufferID bufferID);
void PaletteData_LoadNarc(PaletteData *paletteData, enum NarcID narcID, u32 narcMemberIdx, enum HeapID heapID, enum PaletteBufferID bufferID, u32 srcSize, u16 destStart);

void ov12_0222DFC4(UnkStruct_ov12_0222DFC4 *arg0) {
    u8 *sp14;
    void *sp10;
    s32 temp_r6;
    u8 *temp_r4;
    void *temp_r0;
    void *temp_r7;

    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x2D, 1U, arg0->unk_30, 3U, 0U, 0U, 1, HEAP_ID_21);
    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 2U, arg0->unk_30, 3U, 0U, 0U, 1, HEAP_ID_21);
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x2D, 3U, arg0->unk_30, 1U, 0U, 0U, 1, HEAP_ID_21);
    GfGfxLoader_LoadScrnData(NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 4U, arg0->unk_30, 1U, 0U, 0U, 1, HEAP_ID_21);
    ov12_0222DF30(arg0, 0, 0);
    PaletteData_LoadNarc(arg0->unk_5C, NARC_INDEX_CONTEST__GRAPHIC__CONTEST_BG, 0x1DU, HEAP_ID_21, PLTTBUF_MAIN_BG, 0U, 0U);
    temp_r7 = Heap_Alloc(0x15U, 0x20U);
    temp_r0 = Heap_Alloc(0x15U, 0x20U);
    sp10 = temp_r0;
    temp_r4 = (u8 *)PaletteData_GetUnfadedBuf(arg0->unk_5C, PLTTBUF_MAIN_BG);
    sp14 = (u8 *)PaletteData_GetFadedBuf(arg0->unk_5C, PLTTBUF_MAIN_BG);
    temp_r6 = ov12_022451D0[0] << 5;
    MIi_CpuCopy16(temp_r4 + temp_r6, temp_r7, 0x20U);
    MIi_CpuCopy16(temp_r4 + (ov12_022451D0[arg0->unk_00->unk_123] << 5), sp10, 0x20U);
    MIi_CpuCopy16(temp_r7, temp_r4 + (ov12_022451D0[arg0->unk_00->unk_123] << 5), 0x20U);
    MIi_CpuCopy16(temp_r0, temp_r4 + temp_r6, 0x20U);
    MIi_CpuCopy16(temp_r7, sp14 + (ov12_022451D0[arg0->unk_00->unk_123] << 5), 0x20U);
    MIi_CpuCopy16(temp_r0, sp14 + temp_r6, 0x20U);
    Heap_Free(temp_r7);
    Heap_Free(temp_r0);
}
