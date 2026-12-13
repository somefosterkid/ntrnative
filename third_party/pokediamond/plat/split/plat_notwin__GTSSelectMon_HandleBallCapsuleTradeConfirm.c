/* GTSSelectMon_HandleBallCapsuleTradeConfirm: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/menu.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/select_pokemon.h"
#include "menu.h"
#include "render_window.h"

int GTSSelectMon_HandleBallCapsuleTradeConfirm(GTSApplicationState *appState)
{
    int result = Menu_ProcessInputAndHandleExit(appState->yesNoMenu, HEAP_ID_62);

    if (result != MENU_NOTHING_CHOSEN) {
        if (result == MENU_CANCEL) {
            Window_EraseMessageBox(&appState->confirmationWindow, 0);
            appState->currentScreenInstruction = GTS_SELECTMON_HANDLE_INPUT;
        } else {
            appState->selectedBoxMon = GTSApplication_GetSelectedBoxMon(appState->playerData->party, appState->playerData->pcBoxes, appState->selectedBoxId, appState->partySlotIndex);
            appState->currentScreenInstruction = GTS_SELECTMON_FADE_AND_EXIT;
            GTSApplication_SetNextScreenWithArgument(appState, GTS_SCREEN_DEPOSIT, SCREEN_ARGUMENT_NONE);
        }
    }

    return 3;
}
