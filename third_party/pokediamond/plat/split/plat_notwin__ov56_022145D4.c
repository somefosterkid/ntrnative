/* ov56_022145D4: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "string_list.h"

#include "../notwin/ov56_022145D4.h"

extern const ListMenuTemplate ov56_02216414;
extern const UnkStruct_ov56_022145D4_1 ov56_02216480[4];
void ov56_02215EA4(UnkStruct_ov56_022145D4 *arg0, int arg1, int arg2);

int ov56_022145D4(UnkStruct_ov56_022145D4 *arg0, int arg1) {
    ListMenuTemplate template = ov56_02216414;
    int i;

    arg0->unk_B8 = StringList_New(4, 54);
    for (i = 0; i < 4; i++) {
        StringList_AddFromMessageBank(arg0->unk_B8, arg0->unk_CC, ov56_02216480[i].unk_00, ov56_02216480[i].unk_04);
    }
    if (Window_IsInUse(&arg0->unk_38C)) {
        Window_EraseStandardFrame(&arg0->unk_38C, 0);
        Window_Remove(&arg0->unk_38C);
    }
    Window_Add(arg0->unk_C0, &arg0->unk_38C, 2, 16, 9, 15, 8, 13, 51);
    Window_DrawStandardFrame(&arg0->unk_38C, 1, 0x1D9, 11);
    template.choices = arg0->unk_B8;
    template.window = &arg0->unk_38C;
    arg0->unk_BC = ListMenu_New(&template, 0, arg0->unk_3DC, 54);
    Window_CopyToVRAM(&arg0->unk_38C);
    ov56_02215EA4(arg0, 5, 0);
    arg0->unk_3B0 = 37;
    return arg1;
}
