/* NamingScreen_VBlankCallback: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "inlines.h"
#include "nitro/os/common/interrupt.h"
#include "render_oam.h"
#include "vram_transfer.h"

void NamingScreen_VBlankCallback(void *param0) {
    VramTransfer_Process();
    RenderOam_Transfer();
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
