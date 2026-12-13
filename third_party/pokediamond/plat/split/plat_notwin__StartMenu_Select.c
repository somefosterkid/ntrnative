/* StartMenu_Select: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/menu.h"
#include "constants/start_menu.h"
#include "field/field_system.h"
#include "field_task.h"
#include "menu.h"
#include "start_menu.h"

#include "../notwin/sub_020358E4.h"

extern const StartMenuActionDP UNK_020F2AD0[];

BOOL StartMenu_Select(FieldTask *fieldTask)
{
    FieldSystem *fieldSystem = FieldTask_GetFieldSystem(fieldTask);
    StartMenu *menu = FieldTask_GetEnv(fieldTask);
    u32 prevPos = Menu_GetCursorPos(menu->menu);

    menu->input = Menu_ProcessInputWithSound(menu->menu, 1504);
    menu->cursorPos = Menu_GetCursorPos(menu->menu);

    if (prevPos != menu->cursorPos) {
        StartMenu_SetCursorPos(menu->sprites[CURSOR_SPRITE_INDEX]->sprite, menu->cursorPos);
        StartMenu_ChangeActiveMenuIcon(menu, prevPos, menu->cursorPos);
        fieldSystem->menuCursorPos = menu->options[menu->cursorPos];
    }

    StartMenu_TryTransitionIconAnimationToWiggle(menu->sprites[menu->cursorPos + 1]->sprite);

    switch (menu->input) {
    case MENU_NOTHING_CHOSEN - 1:
        menu->state = 13;
        break;
    case MENU_NOTHING_CHOSEN:
        break;
    default: {
        const StartMenuActionDP *action = &UNK_020F2AD0[menu->input];

        if (action->callback == (void *)(MENU_NOTHING_CHOSEN - 1)) {
            menu->state = 13;
        } else if (action->callback != (void *)MENU_NOTHING_CHOSEN) {
            return ((BOOL (*)(FieldTask *))action->callback)(fieldTask);
        }
    }
    }

    return TRUE;
}
