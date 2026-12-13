/* GTSSelectMon_WaitForTextAndEraseBox: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "render_window.h"
#include "text.h"

int GTSSelectMon_WaitForTextAndEraseBox(GTSApplicationState *appState)
{
    if (Text_IsPrinterActive(appState->textPrinter) == 0) {
        Window_EraseMessageBox(&appState->confirmationWindow, 0);
        appState->currentScreenInstruction = appState->nextScreenInstruction;
    }

    return 3;
}
