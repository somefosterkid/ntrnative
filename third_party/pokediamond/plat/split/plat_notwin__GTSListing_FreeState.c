/* GTSListing_FreeState: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "gts_application/gts.h"
#include "string_gf.h"

void GTSListing_FreeState(GTSApplicationState *appState)
{
    for (int i = 0; i < 10; i++) {
        String_Free(appState->trainerLocationStrings[i]);
    }

    String_Free(appState->genericMessageBuffer);
    String_Free(appState->title);
}
