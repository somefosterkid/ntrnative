/* ov56_0221295C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "string_list.h"

#include "../notwin/ov56_0221257C.h"

void ListMenuItems_Delete(StringList *list);

void ov56_0221295C(UnkStruct_ov56_0221295C *arg0) {
    if (Window_IsInUse(&arg0->unk_35C) != 0) {
        Window_Remove(&arg0->unk_35C);
    }
    if (Window_IsInUse(&arg0->unk_33C) != 0) {
        Window_Remove(&arg0->unk_33C);
    }
    if (Window_IsInUse(&arg0->unk_39C) != 0) {
        Window_Remove(&arg0->unk_39C);
    }
    if (Window_IsInUse(&arg0->unk_34C) != 0) {
        Window_Remove(&arg0->unk_34C);
    }
    if (Window_IsInUse(&arg0->unk_37C) != 0) {
        Window_Remove(&arg0->unk_37C);
    }
    if (arg0->unk_B4 != NULL) {
        ListMenu_Free(arg0->unk_B4, NULL, NULL);
    }
    if (arg0->unk_B0 != NULL) {
        ListMenuItems_Delete(arg0->unk_B0);
        arg0->unk_B0 = NULL;
    }
    if (Window_IsInUse(&arg0->unk_36C) != 0) {
        Window_Remove(&arg0->unk_36C);
    }
}
