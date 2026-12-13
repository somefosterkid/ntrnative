/* GTSDeposit_HandleGenderInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/menu.h"
#include "generated/genders.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "list_menu.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_list.h"

int GTSDeposit_HandleGenderInput(GTSApplicationState *appState)
{
    u32 input;

    switch (input = GTS_ProcessListMenuInput(appState->activeListMenu, &appState->listMenuCursorIndex)) {
    case MENU_CANCEL:
        ListMenu_Free(appState->activeListMenu, NULL, NULL);
        StringList_Free(appState->menuStringList);
        Window_EraseStandardFrame(&appState->menuButtonWindows[0], 0);
        Window_EraseMessageBox(&appState->bottomInstructionWindow, 0);
        Window_Remove(&appState->menuButtonWindows[0]);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        appState->currentScreenInstruction = GTSDEPOSIT_WAIT_FADE_IN;
        break;

    case GENDER_MALE:
    case GENDER_FEMALE:
    case GENDER_NONE:
        ListMenu_Free(appState->activeListMenu, NULL, NULL);
        StringList_Free(appState->menuStringList);
        Window_EraseStandardFrame(&appState->menuButtonWindows[0], 0);
        Window_Remove(&appState->menuButtonWindows[0]);
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        appState->depositRequirements.gender = input + 1;
        appState->currentScreenInstruction = GTSDEPOSIT_SHOW_LEVEL_PROMPT;
        GTSDeposit_DrawWantedCriteria(appState->gtsMessageLoader, appState->speciesMessageLoader, appState->stringTemplate, &appState->infoWindows[0], appState->depositRequirements.species, appState->depositRequirements.gender, -1);
        break;
    }

    return GTS_LOOP_STATE_MAIN;
}
