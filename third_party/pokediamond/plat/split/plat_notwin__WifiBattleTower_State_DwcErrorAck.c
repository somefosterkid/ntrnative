/* WifiBattleTower_State_DwcErrorAck: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "nitro/pad/common/pad.h"
#include "render_window.h"
#include "system.h"
#include "wifi_battle_tower/app_state.h"
#include "wifi_battle_tower/application.h"

int WifiBattleTower_State_DwcErrorAck(WifiBattleTowerAppState *appState)
{
    if (gSystem.pressedKeys & PAD_BUTTON_A || gSystem.pressedKeys & PAD_BUTTON_B) {
        Window_EraseStandardFrame(&appState->popupWindow, 0);
        appState->state = BT_STATE_INITIAL_PROMPT;
    }

    return BT_LOOP_STATE_MAIN;
}
