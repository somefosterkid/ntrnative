/* GTSDeposit_ShowSpeciesMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"

int GTSDeposit_ShowSpeciesMenu(GTSApplicationState *appState)
{
    appState->activeListMenu = GTS_CreateSpeciesMenu(appState, &appState->menuStringList, &appState->menuButtonWindows[1], appState->gtsMessageLoader, appState->speciesMessageLoader, appState->speciesMenuState, appState->playerData->pokedex);
    appState->listMenuCursorIndex = 0xffff;
    appState->currentScreenInstruction = GTSDEPOSIT_HANDLE_SPECIES_INPUT;

    return GTS_LOOP_STATE_MAIN;
}
