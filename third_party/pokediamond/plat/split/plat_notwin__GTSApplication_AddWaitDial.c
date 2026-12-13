/* GTSApplication_AddWaitDial: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "render_window.h"

void GTSApplication_AddWaitDial(GTSApplicationState *appState)
{
    appState->waitDial = Window_AddWaitDial(&appState->bottomInstructionWindow, 1);
}
