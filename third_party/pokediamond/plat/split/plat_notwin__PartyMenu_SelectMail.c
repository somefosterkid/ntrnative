/* PartyMenu_SelectMail: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "inlines.h"
#include "menu.h"
#include "render_window.h"
#include "string_list.h"

#include "../notwin/sub_02073EEC.h"

void PartyMenu_ClearContextWindow(UnkStruct_PartyMenu_SelectMail *);
void PartyMenu_PrintMediumMessage(UnkStruct_PartyMenu_SelectMail *, s32, s32);
u32 PartyMenu_GetAction(s32);

void PartyMenu_SelectMail(UnkStruct_PartyMenu_SelectMail *param0, s32 *param1) {
    MenuTemplate template;

    PartyMenu_ClearContextWindow(param0);
    PartyMenu_PrintMediumMessage(param0, 0x27, 0);
    param0->unk_6F8 = StringList_New(3, 0xC);
    StringList_AddFromString(param0->unk_6F8, param0->unk_6C4, PartyMenu_GetAction(6));
    StringList_AddFromString(param0->unk_6F8, param0->unk_6C8, PartyMenu_GetAction(7));
    StringList_AddFromString(param0->unk_6F8, param0->unk_6D0, PartyMenu_GetAction(9));
    template.choices = param0->unk_6F8;
    template.window = &param0->window;
    template.fontID = 0;
    template.xSize = 1;
    template.ySize = 3;
    template.lineSpacing = 0;
    template.suppressCursor = 0;
    template.loopAround = 0;
    Window_DrawStandardFrame(&param0->window, 1, 1, 0xE);
    param0->unk_6FC = Menu_NewAndCopyToVRAM(&template, 8, 0, 0, 0xC, 2);
    *param1 = 0xD;
}
