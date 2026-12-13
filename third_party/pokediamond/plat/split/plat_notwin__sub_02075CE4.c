/* PartyMenuCB_PrintThenWaitABPress: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "system.h"

s32 sub_0201BD70(u8);

enum PartyMenuState PartyMenuCB_PrintThenWaitABPress(PartyMenuApplication *application) {
    if (sub_0201BD70(application->unk_B0C) != 0) {
        return PARTY_MENU_STATE_EXEC_CALLBACK;
    }
    if (3 & gSystem.pressedKeys) {
        application->partyMenu->menuSelectionResult = 0;
        return PARTY_MENU_STATE_27;
    }
    return PARTY_MENU_STATE_EXEC_CALLBACK;
}
