/* SetupRequestedMode: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "applications/party_menu/windows.h"
#include "grid_menu_cursor_position.h"
#include "spl_resource.h"
#include "sprite.h"
#include "sprite_system.h"

extern const GridMenuCursorPosition sCursorPosTable_MultiBattle[];
extern const GridMenuCursorPosition sCursorPosTable_SelectOrder[];
extern const GridMenuCursorPosition sCursorPosTable_Basic[];

void SetupRequestedMode(PartyMenuApplication *application)
{
    u8 flags = PARTY_MENU_SHOW_ALL;

    if (application->partyMenu->type == PARTY_MENU_TYPE_MULTI_BATTLE) {
        application->cursorPosTable = sCursorPosTable_MultiBattle;
    } else if (application->partyMenu->mode == PARTY_MENU_MODE_SELECT_CONFIRM
        || application->partyMenu->mode == PARTY_MENU_MODE_BATTLE_TOWER) {
        application->cursorPosTable = sCursorPosTable_SelectOrder;
    } else {
        application->cursorPosTable = sCursorPosTable_Basic;
    }

    if (application->partyMenu->mode != PARTY_MENU_MODE_SELECT_CONFIRM
        && application->partyMenu->mode != PARTY_MENU_MODE_BATTLE_TOWER) {
        Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CONFIRM_BUTTON], FALSE);
        Sprite_SetAnim(application->sprites[PARTY_MENU_SPRITE_CANCEL_BUTTON], 0);

        s16 x, y;
        Sprite_GetPositionXY(application->sprites[PARTY_MENU_SPRITE_CANCEL_BUTTON], &x, &y);
        Sprite_SetPositionXY(application->sprites[PARTY_MENU_SPRITE_CANCEL_BUTTON], x, y - 8);
        flags ^= PARTY_MENU_SHOW_CONFIRM;
    }

    if (application->partyMenu->mode == PARTY_MENU_MODE_UNK_04) {
        Sprite_SetDrawFlag(application->sprites[PARTY_MENU_SPRITE_CANCEL_BUTTON], FALSE);
        flags ^= PARTY_MENU_SHOW_CANCEL;
    }

    PartyMenu_PrintButtonText(application, flags);
}
