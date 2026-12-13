/* ov15_021D9FD4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/easy_chat/ov20_021D2098.h"
#include "applications/pokedex/pokedex_graphics.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"
#include "dpcall/GfGfxLoader_LoadCharData.h"

s32 ov15_021DA044(BgConfig *, s32 *, s32);
s32 ov15_021DA0B8(s32 *);
extern s32 ov15_021DBA00;
extern s32 ov15_021DBA08;

void ov15_021D9FD4(s32 *arg0) {
    BgConfig *temp_r0;

    temp_r0 = ov20_021D2E04(*arg0);
    GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__PMSI, 4U, temp_r0, 3U, 0U, 0U, 1, HEAP_ID_35);
    GfGfxLoader_LoadCharData((PokedexGraphicData *)0x4C, 5U, temp_r0, 3U, 0U, 0U, 1, HEAP_ID_35);
    ov15_021DA044(temp_r0, &ov15_021DBA00, 0);
    ov15_021DA044(temp_r0, &ov15_021DBA08, 1);
    ov15_021DA0B8(arg0);
    Bg_CopyTilemapBufferToVRAM(temp_r0, 3U);
}
