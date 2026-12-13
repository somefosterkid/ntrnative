/* GTSMainMenu_RemoveWindows: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "gts_application/gts.h"

void GTSMainMenu_RemoveWindows(GTSApplicationState *appState)
{
    Window_Remove(&appState->confirmationWindow);
    Window_Remove(&appState->bottomInstructionWindow);

    for (int i = 0; i < 3; i++) {
        Window_Remove(&appState->menuButtonWindows[i]);
    }

    Window_Remove(&appState->titleWindow);
}
