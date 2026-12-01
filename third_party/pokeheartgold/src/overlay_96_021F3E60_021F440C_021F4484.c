#include "global.h"
#include "constants/heap.h"
#include "filesystem_files_def.h"
#include "pokemon.h"
#include "pokemon_types_def.h"
#include "unk_02013FDC.h"
#include "overlay_96_ov96_hud.h"

s32 ov96_021E6168(struct PokeathlonCourseData *, s32, s32, s32 *);
void ov96_021F4484(Ov96Hud *hud);

void ov96_021F4484(Ov96Hud *hud) {
    PokepicTemplate sp20;
    s32 sp10[4];
    s32 spC;
    s32 var_r4;

    var_r4 = 0;
    do {
        spC = var_r4 / 3;
        ov96_021E6168(hud->data, spC, var_r4 % 3, sp10);
        GetMonSpriteCharAndPlttNarcIdsEx(&sp20, *((u16 *)(sp10)), *((u8 *)(((u8 *)(sp10)) + 7)), 2U, (u8)((s32)(*((u8 *)(((u8 *)(sp10)) + 6)))), (u8)((u8)(*((u16 *)(((u8 *)(sp10)) + 2)))), sp10[3]);
        hud->sub.icons[var_r4].charData = sub_0201457C((enum NarcId)(*((u16 *)(((u8 *)(sp10)) + 0x10))), (s32)(*((u16 *)(((u8 *)(sp10)) + 0x12))), hud->heapId, sp10[3], 0, 2, (s32)(*((u16 *)(sp10))));
        hud->sub.icons[var_r4].plttData = sub_02014450((enum NarcId)(*((u16 *)(((u8 *)(sp10)) + 0x10))), (s32)(*((u16 *)(((u8 *)(sp10)) + 0x14))), hud->heapId);
        var_r4 += 1;
    } while (var_r4 < 0xC);
}
