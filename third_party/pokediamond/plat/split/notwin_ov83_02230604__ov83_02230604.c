#include <nitro.h>

#include "main_menu/mystery_gift_app.h"
#include "list_menu.h"
#include "overlay_manager.h"
#include "sound_playback.h"
#include "constants/menu.h"

#include "../notwin/ov83_02230954.h"

extern UnkStruct_ov83_02230A10 ov83_0223B888;

void ov83_02230604(ApplicationManager *appMan, enum MysteryGiftAppState *state, int (*onCancel)(ApplicationManager *));

void ov83_02230604(ApplicationManager *appMan, enum MysteryGiftAppState *state, int (*onCancel)(ApplicationManager *))
{
    MysteryGiftAppData *appData = ApplicationManager_Data(appMan);
    u32 input = ListMenu_ProcessInput(appData->listMenu);

    switch (input) {
    case MENU_NOTHING_CHOSEN:
        break;
    case MENU_CANCEL:
        Sound_PlayEffect(1500);

        if (onCancel) {
            enum MysteryGiftAppState nextState = onCancel(appMan);

            if (nextState != MG_APP_KEEP_PREVIOUS_STATE) {
                *state = nextState;
            }
        }
        break;
    default:
        Sound_PlayEffect(1500);

        if (input) {
            ov83_0223B888.unk_0C = (ov83_StateTransitionFunc)(uintptr_t)input;
            enum MysteryGiftAppState nextState = ov83_0223B888.unk_0C(appMan);

            if (nextState != MG_APP_KEEP_PREVIOUS_STATE) {
                *state = nextState;
            }
        }
        break;
    }
}
