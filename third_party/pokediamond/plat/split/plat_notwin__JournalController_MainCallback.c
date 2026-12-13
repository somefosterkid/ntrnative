/* JournalController_MainCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "nitro/os/common/interrupt.h"

void JournalController_MainCallback(void *data)
{
    JournalManager *journalManager = data;

    Bg_RunScheduledUpdates(journalManager->bgConfig);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
