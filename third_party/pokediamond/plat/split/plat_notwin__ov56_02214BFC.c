/* ov56_02214BFC: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/ov56_02213624.h"
#include "bg_window.h"
#include "list_menu.h"
#include "render_window.h"
#include "sound_playback.h"

BOOL ov56_02213BF4(UnkStruct_ov56_022138A4 *app);
s32 ov56_02211F88(UnkStruct_ov56_022138A4 *app);
BOOL ov56_02214BBC(const UnkStruct_ov56_022138A4_sub *entry);
BOOL ov56_02211EEC(u32 param0);
u32 ov56_02211F10(u32 param0);
void ov56_0221617C(UnkStruct_ov56_022138A4 *app, u32 param1);
void ov56_022160E4(UnkStruct_ov56_022138A4 *app, u32 param1);
void ov56_02215EA4(UnkStruct_ov56_022138A4 *app, u32 param1, u32 param2);
void ov56_02216120(UnkStruct_ov56_022138A4 *app);
u32 NintendoWFC_GetFriendStatus(u32 param0);

s32 ov56_02214BFC(UnkStruct_ov56_022138A4 *app, s32 ret)
{
    s32 result;
    s32 done = 0;
    u16 listPos;
    u32 sel;
    u32 kind;
    u32 sub;
    s32 flag;
    s32 idx;

    if (sub_0201BD70((u8)app->unk_178)) {
        return ret;
    }

    result = ListMenu_ProcessInput(app->unk_BC);
    if (ov56_02213BF4(app)) {
        result = done - 2;
    }

    switch (result) {
    case -1:
        return ret;
    case -2:
        Sound_PlayEffect(0x5DD);
        app->unk_3B0 = 0x13;
        break;
    default:
        Sound_PlayEffect(0x5DD);
        if (result == 1) {
            app->unk_3B0 = 0x13;
            ListMenuGetCurrentItemArrayId(app->unk_B4, &listPos);
            sel = app->unk_0C[listPos];
            app->unk_3E8 = sel;
            if (sel != 0) {
                flag = ov56_02211F88(app);
                idx = sel - 1;
                kind = app->unk_04->entries[idx].unk_1B;
                sub = app->unk_04->entries[idx].unk_21;
                if (app->unk_3E4 != kind || app->unk_3E6 != sub) {
                    ov56_022160E4(app, sel - 1);
                    ov56_02215EA4(app, 0xC, 0);
                    app->unk_3B0 = 0x1D;
                    done = 1;
                } else if (!ov56_02214BBC(&app->unk_04->entries[idx])) {
                    ov56_022160E4(app, sel - 1);
                    ov56_02215EA4(app, 0xC, 0);
                    app->unk_3B0 = 0x1D;
                    done = 1;
                } else if (ov56_02211EEC(kind) && flag < 2) {
                    if (kind == 0xF) {
                        ov56_02215EA4(app, 0x34, 0);
                    } else {
                        ov56_02215EA4(app, 0x42, 0);
                    }
                    app->unk_3B0 = 0x1D;
                    done = 1;
                } else if (sub != app->unk_04->head.unk_21) {
                    if (sub != 0) {
                        ov56_02215EA4(app, 0x44, 0);
                    } else {
                        ov56_02215EA4(app, 0x45, 0);
                    }
                    app->unk_3B0 = 0x3E;
                    done = 1;
                } else {
                    sub = ov56_02211F10(kind);
                    if (sub != 0x11 && NintendoWFC_GetFriendStatus(sel - 1) == 6 && sub_02032FDC(sel - 1)) {
                        ov56_0221617C(app, sub);
                        ov56_022160E4(app, sel - 1);
                        ov56_02215EA4(app, 0xD, 0);
                        app->unk_180 = Window_AddWaitDial(&app->unk_33C, 0x1E2);
                        if (sub != 1) {
                            app->unk_3B0 = 0x2C;
                        } else {
                            app->unk_3B0 = 0x15;
                        }
                        done = 1;
                    }
                }
            }
        } else if (result == 2) {
            app->unk_3B0 = 0x35;
        }
        break;
    }

    if (done == 0) {
        ov56_02216120(app);
    }
    Window_EraseStandardFrame(&app->unk_38C, FALSE);
    Window_Remove(&app->unk_38C);
    ListMenu_Free(app->unk_BC, NULL, NULL);
    ListMenuItems_Delete(app->unk_B8);
    return ret;
}
