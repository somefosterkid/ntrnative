/* aliasfix (rn1): D/P `ListMenuGetItemStr` is NOT Platinum `ListMenu_SetChoices` (pair audit: none). Platinum's prototype of ListMenu_SetChoices under the D/P name; ONE copy for every piece. */
#ifndef DPCALL_LISTMENUGETITEMSTR_H
#define DPCALL_LISTMENUGETITEMSTR_H

#include "list_menu.h"

void ListMenuGetItemStr(ListMenu *menu, StringList *choices);

#endif
