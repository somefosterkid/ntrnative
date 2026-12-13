/* GTSAvatar_LoadGraphics: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "gts_application/gts.h"
#include "nitro/os/ARM9/cache.h"

void GTSAvatar_LoadGraphics(GTSApplicationState *appState)
{
    appState->avatarPaletteHeapPtr = Graphics_GetPlttData(NARC_INDEX_GRAPHIC__RECORD, 7, &(appState->avatarPaletteData), HEAP_ID_62);
    appState->avatarCharDataHeapPtr = Graphics_GetCharData(NARC_INDEX_GRAPHIC__RECORD, 9, 1, &(appState->avatarCharData), HEAP_ID_62);

    DC_FlushRange(appState->avatarCharData, 256 * 256 / 2);
}
