/* ov09_022191C0: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "heap.h"
#include "narc.h"
#include "nnsys/g2d/fmt/g2d_Screen_data.h"
#include "nnsys/g2d/load/g2d_NSC_load.h"
#include "palette.h"
#include "render_window.h"

#include "../notwin/ov09_022191C0.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

s32 BattleBagButtons_InitializeButtonData(void *, u32 *);
u32 BattleSystem_GetOptionsFrame(s32);

void ov09_022191C0(UnkStruct_ov09_022191C0 *arg0) {
    NNSG2dScreenData *sp10;
    u32 temp_r0_2;
    void *temp_r0;

    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x4D, 2U, arg0->unk_04, 6U, 0U, 0U, 0, arg0->unk_00->unk_0C);
    GfGfxLoader_LoadScrnData(NARC_INDEX_BATTLE__GRAPHIC__B_BAG_GRA, 0U, arg0->unk_04, 6U, 0U, 0U, 0, arg0->unk_00->unk_0C);
    temp_r0 = NARC_AllocAndReadWholeMemberByIndexPair(NARC_INDEX_BATTLE__GRAPHIC__B_BAG_GRA, 1, arg0->unk_00->unk_0C);
    NNS_G2dGetUnpackedScreenData(temp_r0, &sp10);
    BattleBagButtons_InitializeButtonData(arg0, sp10->rawData);
    Heap_Free(temp_r0);
    PaletteData_LoadBufferFromFileStart(arg0->unk_08, NARC_INDEX_BATTLE__GRAPHIC__B_BAG_GRA, 3U, arg0->unk_00->unk_0C, PLTTBUF_SUB_BG, 0x180U, 0U);
    PaletteData_LoadBufferFromFileStart(arg0->unk_08, NARC_INDEX_GRAPHIC__PL_FONT, 7U, arg0->unk_00->unk_0C, PLTTBUF_SUB_BG, 0x20U, 0xF0U);
    temp_r0_2 = BattleSystem_GetOptionsFrame(arg0->unk_00->unk_00);
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x26, GetMessageBoxTilesNARCMember(temp_r0_2), arg0->unk_04, 4U, 0x3E2U, 0U, 0, arg0->unk_00->unk_0C);
    PaletteData_LoadBufferFromFileStart(arg0->unk_08, NARC_INDEX_GRAPHIC__PL_WINFRAME, GetMessageBoxPaletteNARCMember(temp_r0_2), arg0->unk_00->unk_0C, PLTTBUF_SUB_BG, 0x20U, 0xE0U);
}
