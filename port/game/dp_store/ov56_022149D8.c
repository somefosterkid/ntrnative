/* ov56_022149D8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "list_menu.h"
#include "message.h"
#include "string_list.h"

typedef struct UnkStruct_ov56_022149D8_Entry {
    u8 unk_00[0x1B];
    u8 unk_1B;
    u8 unk_1C[0x5];
    u8 unk_21;
    u8 unk_22[0x2];
} UnkStruct_ov56_022149D8_Entry;
typedef struct UnkStruct_ov56_02216350 {
    u32 unk_00;
    u32 unk_04;
} UnkStruct_ov56_02216350;
typedef struct UnkStruct_ov56_022149D8 {
    u8 unk_00[0x4];
    UnkStruct_ov56_022149D8_Entry *unk_04;
    u8 unk_08[0x4];
    u8 unk_0C[0xA8];
    ListMenu *unk_B4;
    StringList *unk_B8;
    ListMenu *unk_BC;
    BgConfig *unk_C0;
    u8 unk_C4[0xCC - 0xC4];
    MessageLoader *unk_CC;
    u8 unk_D0[0x38C - 0xD0];
    Window unk_38C;
    u8 unk_39C[0x3B0 - 0x39C];
    s32 unk_3B0;
    u8 unk_3B4[0x3E4 - 0x3B4];
    u16 unk_3E4;
    u16 unk_3E6;
} UnkStruct_ov56_022149D8;

extern const ListMenuTemplate ov56_02216434;
extern const UnkStruct_ov56_02216350 ov56_02216350[];
BOOL ov56_02211E60(u32);
BOOL ov56_02211EA4(u32);
BOOL ov56_02211ECC(u32);
void ov56_022160E4(UnkStruct_ov56_022149D8 *, s32);
void ov56_02215EA4(UnkStruct_ov56_022149D8 *, s32, s32);
void ListMenuGetCurrentItemArrayId(struct ListMenu *list, u16 *index_p);
void AddWindowParameterized(BgConfig *bgConfig, Window *window, u8 bgLayer, u8 tilemapLeft, u8 tilemapTop, u8 width, u8 height, u8 palette, u16 baseTile);
void DrawFrameAndWindow1(Window *window, BOOL skipTransfer, u16 tile, u8 palette);
ListMenu *ListMenuInit(const ListMenuTemplate *template, u16 startListPos, u16 startCursorPos, u8 heapID);
void ListMenuItems_AppendFromMsgData(StringList *list, const MessageLoader *loader, u32 bankEntry, uintptr_t index);
StringList *ListMenuItems_New(u32 capacity, u32 heapID);
void ScheduleWindowCopyToVram(Window *window);

s32 ov56_022149D8(UnkStruct_ov56_022149D8 *arg0, s32 arg1) {
    ListMenuTemplate template;
    u16 itemId;
    u32 i;
    s32 numItems = 3;
    u16 sum;
    s32 idx;
    u8 val;
    u8 cnt;
    const UnkStruct_ov56_02216350 *items;
    s32 msg;

    template = ov56_02216434;
    ListMenuGetCurrentItemArrayId(arg0->unk_B4, &itemId);
    idx = arg0->unk_0C[itemId] - 1;
    val = arg0->unk_04[idx + 1].unk_1B;
    arg0->unk_3E4 = val;
    cnt = arg0->unk_04[idx + 1].unk_21;
    arg0->unk_3E6 = cnt;
    sum = cnt + arg0->unk_04[0].unk_21;
    arg0->unk_B8 = ListMenuItems_New(3, 54);
    items = ov56_02216350;
    for (i = 0; i < 3; i++, items++) {
        if (i == 0) {
            if (ov56_02211ECC(val) || val == 0 || val >= 17) {
                template.maxDisplay--;
                template.count--;
                numItems--;
            } else if (val == 16) {
                if (sum == 2) {
                    ListMenuItems_AppendFromMsgData(arg0->unk_B8, arg0->unk_CC, 26, items->unk_04);
                } else {
                    template.maxDisplay--;
                    template.count--;
                    numItems--;
                }
            } else {
                ListMenuItems_AppendFromMsgData(arg0->unk_B8, arg0->unk_CC, items->unk_00, items->unk_04);
            }
        } else {
            ListMenuItems_AppendFromMsgData(arg0->unk_B8, arg0->unk_CC, items->unk_00, items->unk_04);
        }
    }
    AddWindowParameterized(arg0->unk_C0, &arg0->unk_38C, 2, 16, (3 - numItems) * 2 + 11, 15, numItems * 2, 13, 59);
    DrawFrameAndWindow1(&arg0->unk_38C, 1, 0x1D9, 11);
    template.choices = arg0->unk_B8;
    template.window = &arg0->unk_38C;
    arg0->unk_BC = ListMenuInit(&template, 0, 0, 54);
    ScheduleWindowCopyToVram(&arg0->unk_38C);
    ov56_022160E4(arg0, idx);
    if (val == 15) {
        msg = 3;
    } else if (ov56_02211E60(val)) {
        msg = 2;
    } else if (val == 8) {
        msg = 48;
    } else if (ov56_02211EA4(val)) {
        msg = 47;
    } else if (val == 1) {
        msg = 49;
    } else {
        msg = 4;
    }
    ov56_02215EA4(arg0, msg, 0);
    arg0->unk_3B0 = 43;
    return arg1;
}
