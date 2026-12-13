/* GTSApplication_Search_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand from Platinum source), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/colors.h"
#include "constants/heap.h"
#include "generated/fade_types.h"
#include "gts_application/gts.h"
#include "message.h"
#include "screen_fade.h"
#include "struct_defs/species.h"
#include "text.h"

void GTSSearch_AllocState(GTSApplicationState *appState);
void ov80_02230760(BgConfig *bgConfig);
void ov80_02230840(GTSApplicationState *appState);
void ov80_02230944(GTSApplicationState *appState);
void ov80_022308EC(GTSApplicationState *appState);
void GTSSearch_DrawCriteriaLabels(Window *window, MessageLoader *gtsMessageLoader);
void GTSDeposit_DrawLevelTextAtOrigin(Window *window, MessageLoader *gtsMessageLoader, int messageIndex, int centered, int y, TextColor textColor);
int ov80_02234668(int minLevel, int maxLevel);
void GTSDeposit_DrawSpeciesText(Window *window, MessageLoader *speciesMessageLoader, int messageId, int centered, int y, TextColor textColor);
void GTSDeposit_DrawGenderText(Window *window, MessageLoader *gtsMessageLoader, int gender, int showIfEither, int y, int x, TextColor fallback);

int GTSApplication_Search_Init(GTSApplicationState *appState, int unused)
{
    GTSSearch_AllocState(appState);
    ov80_02230760(appState->bgConfig);
    ov80_02230840(appState);
    ov80_02230944(appState);
    ov80_022308EC(appState);
    GTSSearch_DrawCriteriaLabels(&appState->infoWindows[0], appState->gtsMessageLoader);
    GTSDeposit_DrawSpeciesText(&appState->infoWindows[1], appState->speciesMessageLoader, appState->searchRequirements.species, 2, 0, TEXT_COLOR(1, 2, 0));
    GTSDeposit_DrawGenderText(&appState->infoWindows[3], appState->gtsMessageLoader, appState->searchRequirements.gender, 1, 0, 2, TEXT_COLOR(1, 2, 0));
    GTSDeposit_DrawLevelTextAtOrigin(&appState->infoWindows[5], appState->gtsMessageLoader, ov80_02234668(appState->searchRequirements.level, appState->searchRequirements.level2), 2, 0, TEXT_COLOR(1, 2, 0));
    StartScreenFade(FADE_MAIN_ONLY, FADE_TYPE_BRIGHTNESS_IN, FADE_TYPE_BRIGHTNESS_IN, COLOR_BLACK, 6, 1, HEAP_ID_62);
    appState->currentScreenInstruction = 0;
    return 2;
}
