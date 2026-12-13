/* TownMapAppVBlankCB: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/town_map/defs.h"
#include "applications/town_map/sprites.h"
#include "bg_window.h"
#include "nitro/os/common/interrupt.h"
#include "nnsys/gfd/VramTransferMan/gfd_VramTransferManager.h"

#include "../notwin/ov66_021D75C8.h"

extern const TownMapAppFunctionSetDP ov66_021D95E8[];

void TownMapAppVBlankCB(void *_appData)
{
    TownMapAppData *appData = _appData;

    if (ov66_021D95E8[appData->mode].vBlankCB != NULL) {
        ov66_021D95E8[appData->mode].vBlankCB(appData);
    }

    NNS_GfdDoVramTransfer();

    TownMap_TransferOam(appData);
    Bg_RunScheduledUpdates(appData->bgConfig);

    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
