/* EggHatch_FreeMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "inlines.h"
#include "menu.h"
#include "render_window.h"
#include "string_list.h"

#include "../notwin/sub_02086960.h"

void ListMenuItems_Delete(StringList *list);
void ClearWindowTilemapAndCopyToVram(Window *window);

void EggHatch_FreeMenu(UnkStruct_EggHatch_FreeMenu *param0) {
    Window_EraseStandardFrame(&param0->window, 1);
    ClearWindowTilemapAndCopyToVram(&param0->window);
    Window_Remove(&param0->window);
    Menu_Free(param0->unk_48, NULL);
    ListMenuItems_Delete(param0->unk_44);
}
