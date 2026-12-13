/* sub_0206FD24: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "applications/party_menu/main.h"
#include "bg_window.h"
#include "constants/graphics.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "heap.h"
#include "inlines.h"
#include "narc.h"
#include "nnsys/g2d/load/g2d_NCL_load.h"
#include "render_window.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void sub_0206FD24(PartyMenuApplication *application)
{
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 15, application->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, HEAP_ID_12);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 17, application->bgConfig, BG_LAYER_MAIN_3, 0, 0, FALSE, HEAP_ID_12);

    NNSG2dPaletteData *plttData;
    void *nclr = NARC_AllocAndReadWholeMemberByIndexPair(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 16, HEAP_ID_12);
    NNS_G2dGetUnpackedPaletteData(nclr, &plttData);
    Bg_LoadPalette(BG_LAYER_MAIN_3, plttData->pRawData, plttData->szByte, 0);

    u16 *palette = plttData->pRawData;
    memcpy(application->colors, &palette[PLTT_DEST(3)], NUM_MENU_COLORS * sizeof(u16));
    Heap_FreeExplicit(HEAP_ID_12, nclr);

    Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, PLTT_OFFSET(13), HEAP_ID_12);
    LoadStandardWindowGraphics(application->bgConfig, BG_LAYER_MAIN_0, 1, 14, 0, HEAP_ID_12);
    LoadMessageBoxGraphics(application->bgConfig, BG_LAYER_MAIN_0, 1 + STANDARD_WINDOW_TILE_COUNT, 15, Options_Frame(application->partyMenu->options), HEAP_ID_12);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 3, application->bgConfig, BG_LAYER_SUB_0, 0, 0, FALSE, HEAP_ID_12);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 4, PAL_LOAD_SUB_BG, PLTT_OFFSET(1), PALETTE_SIZE_BYTES, HEAP_ID_12);
    Graphics_LoadTilesToBgLayer(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 12, application->bgConfig, BG_LAYER_SUB_1, 0, 0, FALSE, HEAP_ID_12);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 14, application->bgConfig, BG_LAYER_SUB_1, 0, 0, FALSE, HEAP_ID_12);
    Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_PLIST_GRA, 13, PAL_LOAD_SUB_BG, PLTT_OFFSET(0), PALETTE_SIZE_BYTES, HEAP_ID_12);

    PartyMenu_LoadMemberPanelTilemaps(HEAP_ID_12, application->leadMemberPanel, application->backMemberPanel, application->noneMemberPanel);
    Bg_MaskPalette(BG_LAYER_MAIN_0, 0);
    Bg_MaskPalette(BG_LAYER_SUB_0, 0);
}
