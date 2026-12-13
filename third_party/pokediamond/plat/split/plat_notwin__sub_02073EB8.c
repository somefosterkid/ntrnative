/* PartyMenu_SelectItemGive: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "menu.h"
#include "string_list.h"

#include "../notwin/sub_02073DB4.h"

void ListMenuItems_Delete(StringList *list);

void PartyMenu_SelectItemGive(UnkStruct_sub_02073EB8 *arg0, s32 *arg1) {
    Menu_Free(arg0->unk_6FC, NULL);
    ListMenuItems_Delete(arg0->unk_6F8);
    arg0->unk_5A4->unk_23 = 3;
    *arg1 = 0x1B;
}
