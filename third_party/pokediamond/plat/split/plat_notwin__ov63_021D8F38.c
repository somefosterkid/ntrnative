/* ov63_021D8F38: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+prune), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "constants/graphics.h"
#include "constants/narc.h"
#include "graphics.h"
#include "gx_layers.h"
#include "nitro/gx/g2.h"
#include "nitro/os/common/interrupt.h"
#include "screen_fade.h"

#include "../notwin/ov63_021D8F38.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

void SetMasterBrightnessNeutral(enum DSScreen screen);

void ov63_021D8F38(UnkStruct_ov63_021D8F38 *arg0)
{
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0x80, 0x13U, arg0->unk_0C, 2U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0x80, 0x13U, arg0->unk_0C, 6U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x14U, arg0->unk_0C, 2U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x15U, arg0->unk_0C, 6U, 0U, 0U, 0, HEAP_ID_76);
  Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x12U, PAL_LOAD_MAIN_BG, 0U, 0U, HEAP_ID_76);
  Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x12U, PAL_LOAD_SUB_BG, 0U, 0U, HEAP_ID_76);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0x80, 1U, arg0->unk_0C, 1U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 2U, arg0->unk_0C, 1U, 0U, 0U, 0, HEAP_ID_76);
  Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0U, PAL_LOAD_MAIN_BG, 0U, 0x20U, HEAP_ID_76);
  GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x16U, arg0->unk_0C, 3U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x16U, arg0->unk_0C, 7U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadCharData((PokedexGraphicData *) 0x80, 0x48U, arg0->unk_0C, 5U, 0U, 0U, 0, HEAP_ID_76);
  GfGfxLoader_LoadScrnData(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x49U, arg0->unk_0C, 5U, 0U, 0U, 0, HEAP_ID_76);
  Graphics_LoadPalette(NARC_INDEX_DEMO__TITLE__OP_DEMO, 0x47U, PAL_LOAD_SUB_BG, 0U, 0x20U, HEAP_ID_76);
  GXLayers_EngineAToggleLayers(4U, 0U);
  GXLayers_EngineBToggleLayers(4U, 0U);
  G2x_SetBlendAlpha_(0x04000050U, 2, 8, 0, 0x10);
  G2x_SetBlendAlpha_(0x04001050U, 2, 8, 0, 0x10);
  OS_WaitIrq(1, 1U);
  SetMasterBrightnessNeutral(DS_SCREEN_MAIN);
  SetMasterBrightnessNeutral(DS_SCREEN_SUB);
  GXLayers_TurnBothDispOn();
}
