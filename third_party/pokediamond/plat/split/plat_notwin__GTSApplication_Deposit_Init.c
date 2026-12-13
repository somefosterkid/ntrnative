/* GTSApplication_Deposit_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/colors.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "gts_application/screens/wfc_init.h"
#include "screen_fade.h"

int GTSApplication_Deposit_Init(GTSApplicationState *appState, int unused)
{
    GTSDeposit_AllocState(appState);
    GTSDeposit_InitBgLayers(appState->bgConfig);
    GTSDeposit_LoadGraphics(appState);
    GTSDeposit_InitWindows(appState);

    StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_62);

    GTSApplication_InitNetworkIcon(appState);
    GTSDeposit_DrawWantedCriteria(appState->gtsMessageLoader, appState->speciesMessageLoader, appState->stringTemplate, &appState->infoWindows[0], 0, 3, -1);
    GTSDeposit_DrawOfferedPokemon(appState->gtsMessageLoader, appState->stringTemplate, &appState->infoWindows[3], appState->selectedBoxMon, &appState->offeredPokemonCriteria);

    appState->currentScreenInstruction = GTSDEPOSIT_WAIT_FADE_IN;

    return GTS_LOOP_STATE_WAIT_FADE;
}
