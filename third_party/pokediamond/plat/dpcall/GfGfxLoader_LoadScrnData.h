/* aliasfix (rn1): D/P `GfGfxLoader_LoadScrnData` is NOT Platinum `Graphics_LoadTilemapToBgLayer` (pair audit: mixed). Platinum's prototype of Graphics_LoadTilemapToBgLayer under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_GFGFXLOADER_LOADSCRNDATA_H
#define DPCALL_GFGFXLOADER_LOADSCRNDATA_H

#include "graphics.h"

void GfGfxLoader_LoadScrnData(enum NarcID narcID, u32 narcMemberIdx, BgConfig *bgConfig, u32 bgLayer, u32 offset, u32 size, BOOL compressed, enum HeapID heapID);

#endif
