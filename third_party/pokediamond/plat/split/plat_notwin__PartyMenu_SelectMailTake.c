/* PartyMenu_SelectMailTake: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "inlines.h"
#include "menu.h"
#include "render_window.h"
#include "string_list.h"

#include "../notwin/sub_020741A4.h"

void ListMenuItems_Delete(StringList *list);

s32 PartyMenu_PrintLongMessage(UnkStruct_PartyMenu_SelectMailTake *, s32, s32);
s32 PartyMenuCB_TakeMail_Transfer(UnkStruct_PartyMenu_SelectMailTake *);
s32 PartyMenuCB_TakeMail_PromptRemoval(UnkStruct_PartyMenu_SelectMailTake *);

void PartyMenu_SelectMailTake(UnkStruct_PartyMenu_SelectMailTake *param0, s32 *param1) {
    Window_EraseStandardFrame(&param0->window, 1);
    Menu_Free(param0->unk_6FC, NULL);
    ListMenuItems_Delete(param0->unk_6F8);
    PartyMenu_PrintLongMessage(param0, 0x2B, 1);
    param0->unk_B18 = PartyMenuCB_TakeMail_Transfer;
    param0->unk_B1C = PartyMenuCB_TakeMail_PromptRemoval;
    param0->unk_B22 = 0x16;
    *param1 = 0x14;
}
