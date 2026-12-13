/* GTSWFCInit_ExitScreen: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/colors.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/wfc_init.h"
#include "network_icon.h"
#include "screen_fade.h"

int GTSWFCInit_ExitScreen(GTSApplicationState *appState)
{
    NetworkIcon_Destroy();
    GTSApplication_DestroyWaitDial(appState);
    StartScreenFade(FADE_BOTH_SCREENS, FADE_TYPE_BRIGHTNESS_OUT, FADE_TYPE_BRIGHTNESS_OUT, COLOR_BLACK, 6, 1, HEAP_ID_62);

    appState->currentScreenInstruction = GTSWFCINIT_ASK_TO_SETUP_CONNECTION;
    appState->fadeBothScreens = TRUE;

    return GTS_LOOP_STATE_FINISH;
}
