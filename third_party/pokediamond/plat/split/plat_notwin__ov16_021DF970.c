/* SearchingMessage: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_main.h"
#include "bg_window.h"
#include "constants/heap.h"
#include "string_gf.h"
#include "text.h"

void SearchingMessage(s32 *arg0, enum HeapID arg1) {
    String *temp_r0;
    s32 temp_r5;

    temp_r5 = *arg0;
    Window_FillTilemap(temp_r5 + 4, 0U);
    temp_r0 = PokedexMain_GetMessage(0x5E, arg1);
    Text_AddPrinterWithParamsAndColor(temp_r5 + 4, 0U, temp_r0, 0x60U, 0x80U, 0U, 0x20100U, NULL);
    String_Free(temp_r0);
    Bg_SetPriority(1U, 0U);
    Bg_SetPriority(2U, 1U);
}
