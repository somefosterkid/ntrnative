/* GTSApplication_VBlankCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "nitro/os/common/interrupt.h"
#include "render_oam.h"
#include "vram_transfer.h"

void GTSApplication_VBlankCallback(void *appStatePtr)
{
    GTSApplicationState *appState = appStatePtr;

    if (appState->updateBoxPalettesFunc) {
        appState->updateBoxPalettesFunc(appStatePtr);
        appState->updateBoxPalettesFunc = NULL;
    }

    VramTransfer_Process();
    RenderOam_Transfer();

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
