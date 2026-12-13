/* PartyMenu_AddWindows: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/party_menu/defs.h"
#include "bg_window.h"

void AddPartyMemberWindows(BgConfig *bgConfig, Window *target, const WindowTemplate *source);
extern const WindowTemplate sMemberWindowTemplates[];
extern const WindowTemplate UNK_020F97AC[];
extern const WindowTemplate UNK_020F97FC[];
extern const WindowTemplate sYesNoChoiceTemplate[];
extern const WindowTemplate UNK_020F9724;
extern const WindowTemplate UNK_020F972C;
extern const WindowTemplate UNK_020F9734;
extern const WindowTemplate UNK_020F973C;
extern const WindowTemplate UNK_020F9744;
extern const WindowTemplate UNK_020F974C;
extern const WindowTemplate UNK_020F9754;

void PartyMenu_AddWindows(PartyMenuApplication *application)
{
    const WindowTemplate *templates = sMemberWindowTemplates;

    AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB0], templates);
    AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB2], UNK_020F97AC);
    AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB4], UNK_020F97FC);

    if (application->partyMenu->type == PARTY_MENU_TYPE_MULTI_BATTLE) {
        AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB1], &templates[30]);
        AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB3], &templates[35]);
        AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB5], &templates[40]);
    } else {
        AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB1], &templates[5]);
        AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB3], &templates[15]);
        AddPartyMemberWindows(application->bgConfig, &application->windows[PARTY_MENU_WIN_NAME_MEMB5], &templates[25]);
    }

    if (application->partyMenu->mode == PARTY_MENU_MODE_SELECT_CONFIRM
        || application->partyMenu->mode == PARTY_MENU_MODE_BATTLE_TOWER) {
        WindowTemplate template = sYesNoChoiceTemplate[7];
        template.tilemapTop = 22;
        Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_CANCEL_BUTTON], &template);
    } else {
        Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_CANCEL_BUTTON], &UNK_020F9724);
    }

    Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_CONFIRM_BUTTON], &UNK_020F972C);
    Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_SHORT_MESSAGE], &UNK_020F9734);
    Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_MEDIUM_MESSAGE], &UNK_020F973C);
    Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_LONG_MESSAGE], &UNK_020F9744);
    Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_GIVE_ITEM_OR_MAIL], &UNK_020F974C);
    Window_AddFromTemplate(application->bgConfig, &application->windows[PARTY_MENU_WIN_MOVE_LIST], &UNK_020F9754);
}
