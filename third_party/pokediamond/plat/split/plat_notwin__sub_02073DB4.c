/* PartyMenu_ClearContextWindow: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "bg_window.h"
#include "menu.h"
#include "render_window.h"
#include "string_list.h"

void ListMenuItems_Delete(StringList *list);
void ClearWindowTilemapAndScheduleTransfer(Window *window);

void PartyMenu_ClearContextWindow(PartyMenuApplication *application) {
    Window_EraseStandardFrame(application->menuWindows, 1U);
    ClearWindowTilemapAndScheduleTransfer(application->menuWindows);
    Menu_Free((Menu *) application->contextMenuChoices, NULL);
    ListMenuItems_Delete((StringList *) application->menuStrings[0x13]);
    Window_Remove(application->menuWindows);
}
