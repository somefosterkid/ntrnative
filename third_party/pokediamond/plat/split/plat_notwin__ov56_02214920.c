/* ov56_02214920: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "string_list.h"

#include "../notwin/ov56_022145D4.h"

BOOL ov56_02213BF4(UnkStruct_ov56_02214920 *arg0);
void ov56_02216120(UnkStruct_ov56_02214920 *arg0);
s32 ov56_0221617C(void *arg0, s32 arg1);
void ClearFrameAndWindow1(Window *window, u8 skipTransfer);
void DestroyListMenu(ListMenu *menu, u16 *outListPos, u16 *outCursorPos);
void ListMenuItems_Delete(StringList *list);
BOOL PlaySE(u16 seqID);
void RemoveWindow(Window *window);

int ov56_02214920(UnkStruct_ov56_02214920 *arg0, int arg1) {
    u32 input;

    if (sub_0201BD70((u8)arg0->unk_178)) {
        return arg1;
    }
    input = ListMenu_ProcessInput(arg0->unk_BC);
    if (ov56_02213BF4(arg0)) {
        input = -2;
    }
    switch (input) {
    case -1:
        return arg1;
    case -2:
        PlaySE(0x5DD);
        arg0->unk_3B0 = 36;
        break;
    default:
        PlaySE(0x5DD);
        ov56_0221617C(arg0, input);
        arg0->unk_3B0 = 19;
        ov56_02216120(arg0);
        break;
    }
    ClearFrameAndWindow1(&arg0->unk_38C, 0);
    RemoveWindow(&arg0->unk_38C);
    DestroyListMenu(arg0->unk_BC, NULL, &arg0->unk_3DE[arg0->unk_3E2]);
    ListMenuItems_Delete(arg0->unk_B8);
    return arg1;
}
