/* GTSApplication_CleanupGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "char_transfer.h"
#include "gts_application/avatar.h"
#include "gts_application/gts.h"
#include "pltt_transfer.h"
#include "render_oam.h"
#include "sprite.h"
#include "sprite_resource.h"
#include "sprite_transfer.h"

void GTSApplication_CleanupGraphics(GTSApplicationState *appState)
{
    GTSAvatar_FreeGraphics(appState);

    SpriteTransfer_ResetCharTransfer(appState->spriteResource[0][0]);
    SpriteTransfer_ResetCharTransfer(appState->spriteResource[1][0]);
    SpriteTransfer_ResetPlttTransfer(appState->spriteResource[0][1]);
    SpriteTransfer_ResetPlttTransfer(appState->spriteResource[1][1]);

    for (int i = 0; i < 4; i++) {
        SpriteResourceCollection_Delete(appState->spriteResourceCollection[i]);
    }

    SpriteList_Delete(appState->spriteList);
    appState->spriteList = NULL;

    RenderOam_Free();
    CharTransfer_Free();
    PlttTransfer_Free();
}
