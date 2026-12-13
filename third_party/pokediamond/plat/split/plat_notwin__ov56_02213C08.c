/* ov56_02213C08: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/application.h"
#include "list_menu.h"
#include "sprite.h"

#include "../notwin/ov56_02213C08.h"

int ov56_02212EFC(void);
int ov56_02212F28(UnkStruct_ov56_02213C08 *arg0);
void ov56_02213938(UnkStruct_ov56_02213C08 *arg0);
void ov56_022138A4(UnkStruct_ov56_02213C08 *arg0, u16 arg1);

void ov56_02213C08(UnkStruct_ov56_02213C08 *arg0) {
    u16 cursorPos;
    u16 itemsAbove;
    int count = ov56_02212EFC();
    int changed = ov56_02212F28(arg0);

    if (arg0->unk_08 != count || changed != 0) {
        ListMenuItems_DestroyMenuStrings(arg0->unk_B0);
        ListMenuSetTemplateField(arg0->unk_B4, 2, count + 2);
        if (count > 3) {
            ListMenuSetTemplateField(arg0->unk_B4, 3, 5);
        } else {
            ListMenuSetTemplateField(arg0->unk_B4, 3, count + 2);
        }
        ov56_02213938(arg0);
        ListMenu_GetListAndCursorPos(arg0->unk_B4, &cursorPos, &itemsAbove);
        if (count >= 3 && count - 3 <= cursorPos) {
            cursorPos = count - 3;
        }
        ListMenuTestInput(arg0->unk_B4, NULL, cursorPos, itemsAbove, 0, NULL, NULL);
        ListMenu_Draw(arg0->unk_B4);
        arg0->unk_08 = count;
    }
    ListMenu_GetListAndCursorPos(arg0->unk_B4, &cursorPos, &itemsAbove);
    if (arg0->unk_08 + 2 <= cursorPos + itemsAbove) {
        while (arg0->unk_08 + 2 <= cursorPos + itemsAbove) {
            if (cursorPos != 0) {
                cursorPos--;
            } else if (itemsAbove != 0) {
                itemsAbove--;
            }
        }
        ListMenuTestInput(arg0->unk_B4, NULL, cursorPos, itemsAbove, 0, NULL, NULL);
        ListMenu_Draw(arg0->unk_B4);
    }
    ov56_022138A4(arg0, cursorPos);
    GTSApplication_SetSpritePosition(arg0->unk_330, 16, (itemsAbove * 3 + 6) * 8);
    if (cursorPos != 0) {
        GTSApplication_SetSpritePosition(arg0->unk_328, 128, 32);
        Sprite_SetDrawFlag(arg0->unk_328, 1);
    } else {
        Sprite_SetDrawFlag(arg0->unk_328, 0);
    }
    if (cursorPos < arg0->unk_08 - 3) {
        GTSApplication_SetSpritePosition(arg0->unk_32C, 128, 156);
        Sprite_SetDrawFlag(arg0->unk_32C, 1);
    } else {
        Sprite_SetDrawFlag(arg0->unk_32C, 0);
    }
}
