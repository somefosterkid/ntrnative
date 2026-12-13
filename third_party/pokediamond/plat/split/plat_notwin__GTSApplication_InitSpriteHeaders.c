/* GTSApplication_InitSpriteHeaders: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "gx_layers.h"
#include "nitro/gx/gx.h"
#include "sprite_util.h"

void GTSApplication_InitSpriteHeaders(GTSApplicationState *appState)
{
    SpriteResourcesHeader_Init(&appState->cursorSpriteResourceHeader, 0, 0, 0, 0, -1, -1, 0, 0, appState->spriteResourceCollection[0], appState->spriteResourceCollection[1], appState->spriteResourceCollection[2], appState->spriteResourceCollection[3], NULL, NULL);
    SpriteResourcesHeader_Init(&appState->avatarSpriteResourceHeader, 1, 1, 1, 1, -1, -1, 0, 0, appState->spriteResourceCollection[0], appState->spriteResourceCollection[1], appState->spriteResourceCollection[2], appState->spriteResourceCollection[3], NULL, NULL);
    GXLayers_EngineAToggleLayers(GX_PLANEMASK_OBJ, 1);
    GXLayers_EngineBToggleLayers(GX_PLANEMASK_OBJ, 1);
}
