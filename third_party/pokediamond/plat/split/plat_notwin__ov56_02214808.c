/* ov56_02214808: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "string_list.h"

#include "../notwin/ov56_022145D4.h"

extern const ListMenuTemplate ov56_02216414;
extern const UnkStruct_ov56_022145D4_1 ov56_022164A0[4];
extern const UnkStruct_ov56_022145D4_1 ov56_022164C0[4];

BOOL ov56_02214808(UnkStruct_ov56_02214808 *arg0, u32 arg1) {
    ListMenuTemplate template;
    const UnkStruct_ov56_022145D4_1 *items;
    int count;
    int i;

    if (arg1 == 0) {
        items = ov56_022164A0;
        count = 4;
        arg0->unk_3E2 = 1;
    } else {
        items = ov56_022164C0;
        count = 4;
        arg0->unk_3E2 = 0;
    }
    template = ov56_02216414;
    arg0->unk_B8 = StringList_New(count, 54);
    for (i = 0; i < count; i++) {
        StringList_AddFromMessageBank(arg0->unk_B8, arg0->unk_CC, items[i].unk_00, items[i].unk_04);
    }
    if (Window_IsInUse(&arg0->unk_38C)) {
        Window_EraseStandardFrame(&arg0->unk_38C, 0);
        Window_Remove(&arg0->unk_38C);
    }
    Window_Add(arg0->unk_C0, &arg0->unk_38C, 2, 16, 9, 15, count * 2, 13, 59 - count * 2);
    Window_DrawStandardFrame(&arg0->unk_38C, 1, 0x1D9, 11);
    template.choices = arg0->unk_B8;
    template.window = &arg0->unk_38C;
    arg0->unk_BC = ListMenu_New(&template, 0, arg0->unk_3DE[arg0->unk_3E2], 54);
    Window_CopyToVRAM(&arg0->unk_38C);
    return 1;
}
