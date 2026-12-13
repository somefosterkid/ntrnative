/* aliasfix (rn1): D/P `GfGfxLoader_LoadCharData` is NOT Platinum `PokedexGraphics_LoadGraphicNarcCharacterData` (pair audit: mixed). Platinum's prototype of PokedexGraphics_LoadGraphicNarcCharacterData under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_GFGFXLOADER_LOADCHARDATA_H
#define DPCALL_GFGFXLOADER_LOADCHARDATA_H

#include "applications/pokedex/pokedex_graphics.h"

u32 GfGfxLoader_LoadCharData(PokedexGraphicData *pokedexGraphicData, u32 memberIndex, BgConfig *bgConfig, u32 bgLayer, u32 tileStart, u32 size, BOOL isCompressed, enum HeapID heapID);

#endif
