/* ov75_021E7214: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "narc.h"
#include "render_window.h"

#include "../notwin/ov75_021E7214.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov75_021E7214(UnkStruct_ov75_021E7214 *arg0)
{
  unsigned int new_var;
  arg0->unk_D4 = NARC_ctor(NARC_INDEX_GRAPHIC__PL_BAG_GRA, HEAP_ID_6);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0xD, 7U, arg0->unk_00, 1U, 0U, 0U, 0, HEAP_ID_6);
  GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 0xAU, arg0->unk_00, 1U, 0U, 0U, 0, HEAP_ID_6);
  GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 9U, arg0->unk_00, 3U, 0U, 0U, 0, HEAP_ID_6);
  Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 8U, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_6);
  Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 0x12U, PAL_LOAD_MAIN_BG, 0x1A0U, 0x20U, HEAP_ID_6);
  new_var = 0x160U;
  Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, new_var, HEAP_ID_6);
  LoadStandardWindowGraphics(arg0->unk_00, 0U, 0x3F7U, 0xEU, 0U, 6U);
  LoadMessageBoxGraphics(arg0->unk_00, 0U, 0x3D9U, 0xCU, (u8) ((u8) Options_Frame(arg0->unk_D0)), 6U);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0xD, 0xBU, arg0->unk_00, 5U, 0U, 0U, 0, HEAP_ID_6);
  Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 0xCU, PAL_LOAD_SUB_BG, 0U, 0U, HEAP_ID_6);
  GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 0xDU, arg0->unk_00, 5U, 0U, 0U, 0, HEAP_ID_6);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0xD, 0x25U, arg0->unk_00, 7U, 0U, 0U, 0, HEAP_ID_6);
  GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 0x24U, arg0->unk_00, 7U, 0U, 0U, 0, HEAP_ID_6);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0xD, 0xFU, arg0->unk_00, 4U, 0U, 0U, 0, HEAP_ID_6);
  Graphics_LoadPalette(NARC_INDEX_GRAPHIC__PL_BAG_GRA, 0xEU, PAL_LOAD_SUB_BG, 0x40U, 0x40U, HEAP_ID_6);
}
