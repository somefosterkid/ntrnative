/* ov16_021E4B14: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_search.h"

#include "../notwin/ov16_021E4B14.h"

void ov16_021E4B14(PokedexGraphicData **arg0, UnkStruct_ov16_021E4B14_1 *arg1, UnkStruct_ov16_021E4B14 *arg2) {
    PokedexGraphicData *temp_r4;

    temp_r4 = *arg0;
    if (PokedexSearch_GetScreenState(arg2->unk_04) == 1) {
        if (arg1->unk_24 == 0) {
            PokedexGraphics_TransformCursor(temp_r4, arg1->unk_00, arg1->unk_04, 0x20, 0x20);
            return;
        }
        PokedexGraphics_SetCursorPosAndSize(temp_r4, arg1->unk_00, arg1->unk_04, 0x20, 0x20);
    }
}
