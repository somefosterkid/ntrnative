/* ov16_021EA13C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokedex/pokedex_graphics.h"
#include "applications/pokedex/pokedex_panel.h"
#include "applications/pokedex/pokedex_sort.h"

#include "../notwin/ov16_021EA13C.h"

s32 ov16_021EA17C(PokedexGraphicData **, void *);
s32 ov16_021EA18C(PokedexGraphicData **, s32);

void ov16_021EA13C(PokedexGraphicData **arg0, UnkStruct_ov16_021EA13C_1 *arg1, UnkStruct_ov16_021EA13C *arg2) {
    s32 temp_r0;

    if (ov21_021D3998(arg2->unk_08) == 1) {
        temp_r0 = ov16_021EA18C(arg0, 1);
        if (arg2->unk_30 == 0) {
            if (temp_r0 != 0) {
                PokedexGraphics_CurrentButtonTransformation(arg1->unk_14, *arg0);
            }
            ov16_021EA17C(arg0, arg1);
        }
    } else {
        ov16_021EA18C(arg0, 0);
    }
}
