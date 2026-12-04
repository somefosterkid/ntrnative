#include "global.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "pokemon.h"
#include "pokemon_types_def.h"
#include "unk_02013FDC.h"
#include "overlay_96_ov96_hud.h"
#include "overlay_96_sprite_res_man.h"

void ov96_021E6168(struct PokeathlonCourseData *, s32, s32, Ov96SpriteResDesc *);
void ov96_021F4484(Ov96Hud *hud);

void ov96_021F4484(Ov96Hud *hud) {
    PokepicTemplate sp20;
    Ov96SpriteResDesc sp10;
    s32 spC;
    s32 var_r4;

    var_r4 = 0;
    do {
        spC = var_r4 / 3;
        ov96_021E6168(hud->data, spC, var_r4 % 3, &sp10);
        GetMonSpriteCharAndPlttNarcIdsEx(&sp20, sp10.species, sp10.unk_7, 2U, (u8)sp10.unk_6, (u8)sp10.unk_2, sp10.unk_C);
        hud->sub.icons[var_r4].charData = sub_0201457C((enum NarcId)sp20.narcID, (s32)sp20.charDataID, hud->heapId, sp10.unk_C, 0, 2, (s32)sp10.species);
        hud->sub.icons[var_r4].plttData = sub_02014450((enum NarcId)sp20.narcID, (s32)sp20.palDataID, hud->heapId);
        var_r4 += 1;
    } while (var_r4 < 0xC);
}
