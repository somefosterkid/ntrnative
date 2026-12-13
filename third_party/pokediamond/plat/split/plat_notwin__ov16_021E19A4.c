/* ov16_021E19A4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_panel.h"
#include "applications/pokedex/pokedex_sort.h"

#include "../notwin/ov16_021E19A4.h"

s32 ov16_021E19DC(PokedexGraphicData **, void *);
s32 ov16_021E19EC(PokedexGraphicData **, s32);

void ov16_021E19A4(PokedexGraphicData **arg0, UnkStruct_ov16_021E19A4_1 *arg1, UnkStruct_ov16_021E19A4 *arg2) {
    if (ov21_021D3998(arg2->unk_04) == 1) {
        if (ov16_021E19EC(arg0, 1) != 0) {
            PokedexGraphics_CurrentButtonTransformation(arg1->unk_18, *arg0);
        }
        ov16_021E19DC(arg0, arg1);
        return;
    }
    ov16_021E19EC(arg0, 0);
}
