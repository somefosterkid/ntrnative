/* GTSDeposit_ShowCharpadMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"

int GTSDeposit_ShowCharpadMenu(GTSApplicationState *appState)
{
    appState->activeListMenu = GTS_CreateCharpadMenu(appState, &appState->menuStringList, &appState->menuButtonWindows[0], appState->gtsMessageLoader);
    appState->listMenuCursorIndex = 0xffff;
    appState->currentScreenInstruction = GTSDEPOSIT_HANDLE_CHARPAD_INPUT;

    return GTS_LOOP_STATE_MAIN;
}
