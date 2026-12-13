/* GTSWFCInit_RestartConnection: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "gts_application/screens/wfc_init.h"
#include "nitro/pad/common/pad.h"
#include "render_window.h"
#include "system.h"

int GTSWFCInit_RestartConnection(GTSApplicationState *appState)
{
    if (gSystem.pressedKeys & PAD_BUTTON_A || gSystem.pressedKeys & PAD_BUTTON_B) {
        Window_EraseStandardFrame(&appState->networkErrWindow, 0);
        appState->currentScreenInstruction = GTSWFCINIT_ASK_TO_SETUP_CONNECTION;
    }

    return GTS_LOOP_STATE_MAIN;
}
