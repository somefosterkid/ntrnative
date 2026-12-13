/* GTSMainMenu_HandleConfirmationMenu: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/heap.h"
#include "constants/menu.h"
#include "gts_application/application.h"
#include "gts_application/gts.h"
#include "gts_application/screens/main_menu.h"
#include "menu.h"
#include "render_window.h"
#include "sprite.h"

int GTSMainMenu_HandleConfirmationMenu(GTSApplicationState *appState)
{
    int input = Menu_ProcessInputAndHandleExit(appState->yesNoMenu, HEAP_ID_62);

    if (input != MENU_NOTHING_CHOSEN) {
        if (input == MENU_CANCEL) {
            Window_EraseMessageBox(&appState->confirmationWindow, 1);
            Window_ClearAndCopyToVRAM(&appState->confirmationWindow);
            Sprite_SetAnimateFlag(appState->cursorSprite, TRUE);
            appState->currentScreenInstruction = GTS_MAINMENU_SETUP_BOTTOM_WINDOW_QUESTION;
        } else {
            Window_EraseMessageBox(&appState->confirmationWindow, 1);
            Window_ClearAndCopyToVRAM(&appState->confirmationWindow);
            GTSApplication_SetNextScreenWithArgument(appState, GTS_SCREEN_WFC_INIT, SCREEN_ARGUMENT_NONE);
            appState->currentScreenInstruction = GTS_MAINMENU_BEGIN_LOGOUT_ANIM;
        }
    }

    return GTS_LOOP_STATE_MAIN;
}
