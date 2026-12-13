/* ov53_021D7B60: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+permute), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "font.h"
#include "game_options.h"
#include "graphics.h"
#include "render_window.h"

#include "../notwin/ov53_021D7B60.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void ov53_021D7B60(UnkStruct_ov53_021D7B60 *arg0)
{
  int new_var;
  BgConfig *temp_r4;
  unsigned int new_var2;
  unsigned int new_var3;
  unsigned int new_var4;
  unsigned int new_var5;
  temp_r4 = arg0->unk_00;
  new_var5 = 0x40U;
  Graphics_LoadPalette(NARC_INDEX_GRAPHIC__OEKAKI, 0U, PAL_LOAD_MAIN_BG, 0U, new_var5, HEAP_ID_39);
  Graphics_LoadPalette(NARC_INDEX_GRAPHIC__OEKAKI, 1U, PAL_LOAD_SUB_BG, 0U, new_var5, HEAP_ID_39);
  new_var = HEAP_ID_39;
  new_var4 = 0x1A0U;
  Font_LoadScreenIndicatorsPalette(PAL_LOAD_MAIN_BG, 0x1A0U, new_var);
  new_var3 = new_var4;
  new_var2 = 2U;
  Font_LoadScreenIndicatorsPalette(PAL_LOAD_SUB_BG, new_var3, new_var);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0x4E, new_var2, temp_r4, new_var2, 0U, 0x2000U, 1, HEAP_ID_39);
  GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__OEKAKI, 4U, temp_r4, new_var2, 0U, 0x600U, 1, new_var);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0x4E, 3U, temp_r4, 5U, 0U, 0x2000U, 1, new_var);
  GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__OEKAKI, 5U, temp_r4, 5U, 0U, 0x600U, 1, HEAP_ID_39);
  LoadMessageBoxGraphics(temp_r4, 0U, 1U, 0xAU, (u8) ((s32) Options_Frame(arg0->unk_08->unk_08)), 0x27U);
  LoadStandardWindowGraphics(temp_r4, 0U, 0x1FU, 0xBU, 0U, 0x27U);
}
