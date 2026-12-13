/* GTSSearchListing_RefreshInfoPanel: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/heap.h"
#include "constants/narc.h"
#include "graphics.h"
#include "gts_application/gts.h"
#include "dpcall/GfGfxLoader_LoadScrnData.h"

void GTSSearchListing_RefreshInfoPanel(GTSApplicationState *appState)
{
    if (appState->selectedInfoTab == 0) {
        GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__WORLDTRADE, 27, appState->bgConfig, 1, 0, 32 * 24 * 2, 1, HEAP_ID_62);
        GTSSearchListing_DrawRequirementsInfo(&appState->infoWindows[9], appState->gtsMessageLoader, appState->speciesMessageLoader, &appState->searchResults[appState->selectedSearchResult].requirements);
    } else {
        GfGfxLoader_LoadScrnData(NARC_INDEX_GRAPHIC__WORLDTRADE, 28, appState->bgConfig, 1, 0, 32 * 24 * 2, 1, HEAP_ID_62);
        GTSSearchListing_DrawTrainerLocationText(&appState->infoWindows[9], appState->trainerLocationStrings[0], appState->trainerLocationStrings[1]);
    }
}
