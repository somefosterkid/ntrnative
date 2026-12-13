/* ov56_02213990: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "render_window.h"
#include "string_list.h"

#include "../notwin/ov56_02213990.h"

extern const ListMenuTemplate ov56_022163F4;
int ov56_02213938(UnkStruct_ov56_02213990 *arg0);

void ov56_02213990(UnkStruct_ov56_02213990 *arg0) {
    ListMenuTemplate template;
    int count;

    arg0->unk_B0 = StringList_New(0x22, 0x36);
    count = ov56_02213938(arg0);
    if (Window_IsInUse(&arg0->unk_37C)) {
        Window_EraseMessageBox(&arg0->unk_37C, 0);
        Window_Remove(&arg0->unk_37C);
    }
    Window_Add(arg0->unk_C0, &arg0->unk_37C, 3, 6, 5, 0x15, 0xE, 0xD, 1);
    template = ov56_022163F4;
    template.choices = arg0->unk_B0;
    template.window = &arg0->unk_37C;
    template.count = count + 2;
    template.parent = (void *)arg0;
    arg0->unk_B4 = ListMenu_New(&template, 0, 0, 0x36);
}
