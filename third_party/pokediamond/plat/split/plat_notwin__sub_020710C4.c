/* sub_020710C4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "heap.h"
#include "render_window.h"
#include "sprite.h"
#include "sprite_system.h"

#include "../notwin/sub_02070B28.h"

s32 GetContextMenuEntriesForPartyMon(void *, void *);
s32 PartyMenu_DrawContextMenu(void *, void *, s32);
s32 PartyMenu_LoadContextMenuPrompt(void *);
s32 PartyMenu_PrintMediumMessage(void *, s32, s32);
s32 sub_02071274(void *, void *);
s32 sub_02071280(void *, void *);
s32 sub_020712B4(void *, void *);
s32 sub_020712F0(void *, void *);

void sub_020710C4(UnkStruct_sub_020710C4 *arg0) {
    s32 var_r2;
    u8 temp_r0;
    void *temp_r4;

    Window_EraseMessageBox(&arg0->unk_204, 1U);
    temp_r4 = Heap_Alloc(0xCU, 8U);
    temp_r0 = arg0->unk_5A4->unk_20;
    switch ((s32) temp_r0) {                        /* irregular */
    case 0:
        var_r2 = GetContextMenuEntriesForPartyMon(arg0, temp_r4);
        break;
    case 17:
    case 2:
        var_r2 = sub_020712F0(arg0, temp_r4);
        break;
    case 15:
        var_r2 = sub_02071274(arg0, temp_r4);
        break;
    case 18:
        var_r2 = sub_02071280(arg0, temp_r4);
        break;
    default:
        var_r2 = sub_020712B4(arg0, temp_r4);
        break;
    }
    PartyMenu_DrawContextMenu(arg0, temp_r4, var_r2);
    Heap_FreeExplicit(0xCU, temp_r4);
    PartyMenu_LoadContextMenuPrompt(arg0);
    PartyMenu_PrintMediumMessage(arg0, -1, 1);
    Sprite_SetExplicitPalette2(arg0->unk_5C8, 1);
}
