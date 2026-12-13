/* PokedexMain_DisplayNameNumberText: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_text.h"
#include "bg_window.h"
#include "constants/string.h"
#include "string_gf.h"
#include "text.h"


void PokedexMain_DisplayNameNumberText(Window *arg0, int arg1, int arg2, enum HeapID arg3) {
    u32 sp10;
    String *temp_r0;
    String *temp_r6;

    sp10 = arg3;
    temp_r0 = String_Init(4U, arg3);
    String_FormatInt(temp_r0, arg1, 3U, PADDING_MODE_ZEROES, CHARSET_MODE_EN);
    temp_r6 = PokedexText_NameNumber(arg2, 2, sp10);
    Text_AddPrinterWithParamsAndColor(arg0, 2U, temp_r0, 0x16U, 0U, 0xFFU, 0x30201U, NULL);
    Text_AddPrinterWithParamsAndColor(arg0, 2U, temp_r6, 0x31U, 0U, 0xFFU, 0x30201U, NULL);
    String_Free(temp_r0);
    PokedexText_Free(temp_r6);
}
