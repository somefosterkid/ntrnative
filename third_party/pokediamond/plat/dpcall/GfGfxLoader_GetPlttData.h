/* aliasfix (rn1): D/P `GfGfxLoader_GetPlttData` is NOT Platinum `PokedexGraphics_GetGraphicNarcPaletteData` (pair audit: mixed). Platinum's prototype of PokedexGraphics_GetGraphicNarcPaletteData under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_GFGFXLOADER_GETPLTTDATA_H
#define DPCALL_GFGFXLOADER_GETPLTTDATA_H

#include "applications/pokedex/pokedex_graphics.h"

void *GfGfxLoader_GetPlttData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, NNSG2dPaletteData **paletteData, enum HeapID heapID);

#endif
