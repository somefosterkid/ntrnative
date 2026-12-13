/* PartyMenu_DrawContextMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "../notwin/party_menu_dp.h"
#include "applications/party_menu/context_menu.h"
#include "bg_window.h"
#include "font.h"
#include "menu.h"
#include "nitro/pad/common/pad.h"
#include "render_window.h"
#include "string_list.h"

void PartyMenu_DrawContextMenu(PartyMenuApplicationDP *application, const u8 *entries, u8 numEntries)
{
    Window_Add(application->bgConfig, &application->menuWindows[0], 0, 19, 23 - numEntries * 2, 12, numEntries * 2, 0, 0x240);
    application->contextMenuChoices = StringList_New(numEntries, 12);

    u16 numFieldMoves = 0;
    for (u16 i = 0; i < numEntries; i++) {
        if (entries[i] >= 15) {
            StringList_AddFromString(application->contextMenuChoices, application->menuStrings[15 + numFieldMoves], PartyMenu_GetAction(entries[i]));
            numFieldMoves++;
        } else {
            StringList_AddFromString(application->contextMenuChoices, application->menuStrings[entries[i]], PartyMenu_GetAction(entries[i]));
        }
    }

    MenuTemplate template;
    template.choices = application->contextMenuChoices;
    template.window = &application->menuWindows[0];
    template.fontID = FONT_SYSTEM;
    template.xSize = 1;
    template.ySize = numEntries;
    template.lineSpacing = 0;
    template.suppressCursor = FALSE;

    if (numEntries >= 4) {
        template.loopAround = TRUE;
    } else {
        template.loopAround = FALSE;
    }

    Window_DrawStandardFrame(&application->menuWindows[0], TRUE, 1, 14);
    application->contextMenu = Menu_NewAndCopyToVRAM(&template, 8, 0, 0, 12, PAD_BUTTON_B);
}
