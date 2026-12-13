/* BattleSystem_MenuInput: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/cursor_renderer.h"
#include "constants/battle.h"
#include "global/assert.h"
#include "touch_screen.h"

#include "battle/battle_subscreen.h"
#include "battle/battle_system.h"
#include "battle/cursor_renderer.h"
#include "constants/battle.h"
#include "touch_screen.h"
#include <nitro/mi/memory.h>

extern const BattleMenuConfig ov11_0225FAAC[];
int BattleSystem_MenuKeys(BattleSubscreen *btlSubscreen);
int GetCatchTutorialInput(BattleSubscreen *btlSubscreen);

int BattleSystem_MenuInput(BattleSubscreen *btlSubscreen)
{
    int isKeyInput = 0;
    GF_ASSERT(btlSubscreen->activeMenuConfigIndex != -1);

    const BattleMenuConfig *battleMenuConfig = &ov11_0225FAAC[btlSubscreen->activeMenuConfigIndex];

    if (!battleMenuConfig->touchScreenRects || btlSubscreen->isPanelSliding == TRUE) {
        return 0xffffffff;
    }

    GF_ASSERT(battleMenuConfig->buttonResults);

    int buttonResult, buttonIndex, buttonSlot;

    if (BattleSystem_GetBattleType(btlSubscreen->battleSys) & BATTLE_TYPE_CATCH_TUTORIAL) {
        buttonIndex = GetCatchTutorialInput(btlSubscreen);
    } else {
        buttonIndex = TouchScreen_CheckRectanglePressed(battleMenuConfig->touchScreenRects);

        if (buttonIndex == TOUCHSCREEN_INPUT_NONE) {
            buttonIndex = BattleSystem_MenuKeys(btlSubscreen);
            isKeyInput++;
        }
    }

    if (buttonIndex == 0xffffffff) {
        buttonResult = 0xffffffff;
        buttonSlot = 0xff;
    } else {
        buttonResult = battleMenuConfig->buttonResults[buttonIndex];
        buttonSlot = battleMenuConfig->buttonSlots[buttonIndex];
    }

    if (battleMenuConfig->processInput) {
        buttonResult = battleMenuConfig->processInput(btlSubscreen, buttonResult, buttonSlot);

        if (buttonResult != 0xffffffff) {
            if (battleMenuConfig->saveCursorPos) {
                battleMenuConfig->saveCursorPos(btlSubscreen, buttonIndex);
            }

            MI_CpuClear8(&btlSubscreen->cursor, sizeof(MenuCursor));
            CursorRenderer_HideAllSprites(btlSubscreen->cursorRenderer);

            if (isKeyInput > 0) {
                btlSubscreen->suppressActivationSfx = 1;
            } else {
                btlSubscreen->suppressActivationSfx = 0;
            }
        }
    }

    return buttonResult;
}
