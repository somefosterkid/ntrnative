/* ov56_02213D98: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "string_list.h"
#include "system.h"

#include "../notwin/ov56_02213D98.h"

void ov56_02213C08(UnkStruct_ov56_02213D98 *arg0);
BOOL ov56_0221620C(UnkStruct_ov56_02213D98 *arg0);
void ov56_02215EA4(UnkStruct_ov56_02213D98 *arg0, int arg1, int arg2);
void ov56_02213030(UnkStruct_ov56_02213D98 *arg0);
BOOL ov56_02213BF4(UnkStruct_ov56_02213D98 *arg0);
void ov56_022160E4(UnkStruct_ov56_02213D98 *arg0, int arg1);
BOOL ov56_02211E88(u8 arg0);
void DestroyListMenu(ListMenu *menu, u16 *outListPos, u16 *outCursorPos);
void ListMenuItems_Delete(StringList *list);
BOOL PlaySE(u16 seqID);
void RemoveWindow(Window *window);
void sub_020331E8(void);

int ov56_02213D98(UnkStruct_ov56_02213D98 *arg0, int arg1) {
    s32 input = -1;

    ov56_02213C08(arg0);
    if (ov04_021D8640() == -1 && (gSystem.pressedKeys & 0x400)) {
        if (ov56_0221620C(arg0)) {
            ov56_02215EA4(arg0, 53, 0);
        } else {
            ov56_02215EA4(arg0, 54, 0);
        }
        PlaySE(0x5DD);
        arg0->unk_3B0 = 20;
        return arg1;
    }
    if (sub_02033250()) {
        ov56_02213030(arg0);
        return arg1;
    }
    if (ov56_02213BF4(arg0)) {
        PlaySE(0x624);
        arg0->unk_3B0 = 47;
        return arg1;
    }
    if (arg0->unk_3D8 == -1 && ov04_021D8640() != -1) {
        arg0->unk_3D8 = ov04_021D8640();
        ov56_022160E4(arg0, arg0->unk_3D8);
        ov56_02215EA4(arg0, 42, 0);
        arg0->unk_3AC = 0;
    } else if (arg0->unk_3D8 != -1 && ov04_021D8640() == -1) {
        RemoveWindow(&arg0->unk_37C);
        DestroyListMenu(arg0->unk_B4, NULL, NULL);
        arg0->unk_B4 = NULL;
        ListMenuItems_Delete(arg0->unk_B0);
        arg0->unk_B0 = NULL;
        ov56_022160E4(arg0, arg0->unk_3D8);
        ov56_02215EA4(arg0, 14, 0);
        sub_020331E8();
        arg0->unk_3B0 = 27;
        return arg1;
    }
    if (arg0->unk_3D8 == -1) {
        input = ListMenu_ProcessInput(arg0->unk_B4);
    }
    switch (input) {
    case -1:
        return arg1;
    case -2:
        PlaySE(0x5DD);
        if (ov56_02211E88(arg0->unk_04->unk_1B)) {
            arg0->unk_3B0 = 39;
        } else {
            arg0->unk_3B4 = 8;
            arg0->unk_3B0 = 56;
            ov56_02215EA4(arg0, 24, 1);
        }
        return arg1;
    default:
        PlaySE(0x5DD);
        if (ov56_02211E88(arg0->unk_04->unk_1B)) {
            arg0->unk_3B0 = 39;
        } else if (input == 32) {
            if (arg0->unk_04->unk_1B == 16) {
                arg0->unk_3B0 = 36;
            } else if (ov56_02211E88(arg0->unk_04->unk_1B)) {
                arg0->unk_3B0 = 39;
            }
        } else {
            arg0->unk_3B0 = 42;
        }
        return arg1;
    }
}
