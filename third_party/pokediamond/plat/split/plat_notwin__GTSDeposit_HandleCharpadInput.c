/* GTSDeposit_HandleCharpadInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/menu.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/deposit.h"
#include "list_menu.h"
#include "render_window.h"
#include "sound_playback.h"
#include "string_list.h"

int GTSDeposit_HandleCharpadInput(GTSApplicationState *appState)
{
    switch (GTS_ProcessListMenuInput(appState->activeListMenu, &appState->listMenuCursorIndex)) {
    case GTS_CHARPAD_TAB_ABC:
    case GTS_CHARPAD_TAB_DEF:
    case GTS_CHARPAD_TAB_GHI:
    case GTS_CHARPAD_TAB_JKL:
    case GTS_CHARPAD_TAB_MNO:
    case GTS_CHARPAD_TAB_PQR:
    case GTS_CHARPAD_TAB_STU:
    case GTS_CHARPAD_TAB_VWX:
    case GTS_CHARPAD_TAB_YZ:
        ListMenu_Free(appState->activeListMenu, &appState->speciesMenuState->charpadScrollPos, &appState->speciesMenuState->charpadCursorPos);
        StringList_Free(appState->menuStringList);
        appState->currentScreenInstruction = GTSDEPOSIT_SHOW_SPECIES_MENU;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    case MENU_CANCEL:
        ListMenu_Free(appState->activeListMenu, &appState->speciesMenuState->charpadScrollPos, &appState->speciesMenuState->charpadCursorPos);
        StringList_Free(appState->menuStringList);
        Window_EraseStandardFrame(&appState->menuButtonWindows[0], 0);
        Window_EraseMessageBox(&appState->bottomInstructionWindow, 0);
        Window_Remove(&appState->menuButtonWindows[0]);
        Window_Remove(&appState->menuButtonWindows[1]);
        GTSApplication_SetNextScreenWithArgument(appState, GTS_SCREEN_SELECT_POKEMON, SCREEN_ARGUMENT_CHOOSE_OFFER_MON);
        appState->currentScreenInstruction = GTSDEPOSIT_BEGIN_EXIT;
        Sound_PlayEffect(SE_CONFIRM_sseq_3);
        break;
    }

    return GTS_LOOP_STATE_MAIN;
}
