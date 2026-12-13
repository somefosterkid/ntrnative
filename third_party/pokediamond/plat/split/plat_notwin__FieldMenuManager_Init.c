/* FieldMenuManager_Init: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand (Platinum field_menu.c + D/P asm)), matched to the D/P asm by tools/dp/dpmatch.py */
#include "bg_window.h"
#include "constants/scrcmd.h"
#include "field/field_system.h"
#include "list_menu.h"
#include "message.h"
#include "overlay005/field_menu.h"
#include "string_gf.h"
#include "string_template.h"

void FieldMenuManager_Init(FieldSystem *fieldSystem, FieldMenuManager *menuManager, u8 anchorX, u8 anchorY, u8 initialCursorPos, u8 canExitWithB, u16 *selectedOptionPtr, StringTemplate *stringTemplate, Window *parentWindow, MessageLoader *messageLoader)
{
    int i;

    if (messageLoader == NULL) {
        menuManager->messageLoader = MessageLoader_Init(1, 26, 0x141, 4);
        menuManager->freeMsgLoaderOnDelete = TRUE;
    } else {
        menuManager->messageLoader = messageLoader;
        menuManager->freeMsgLoaderOnDelete = FALSE;
    }

    menuManager->stringTemplate = stringTemplate;
    menuManager->fieldSystem = fieldSystem;
    menuManager->selectedOptionPtr = selectedOptionPtr;

    menuManager->canExitWithB = canExitWithB;
    menuManager->initialCursorPos = initialCursorPos;
    menuManager->anchorRight = FALSE;
    menuManager->anchorBottom = FALSE;
    menuManager->anchorX = anchorX;
    menuManager->anchorY = anchorY;
    menuManager->optionsCount = 0;
    menuManager->parentWindow = parentWindow;
    menuManager->sysTaskDelay = 3;
    menuManager->cursorPos = initialCursorPos;

    for (i = 0; i < FIELD_MENU_ENTRIES_MAX; i++) {
        menuManager->menuChoicesStrings[i].entry = NULL;
        menuManager->menuChoicesStrings[i].index = 0;
    }

    for (i = 0; i < FIELD_MENU_ENTRIES_MAX; i++) {
        menuManager->listMenuChoicesStrings[i].entry = NULL;
        menuManager->listMenuChoicesStrings[i].index = 0;
        menuManager->choicesAltTextStringIDs[i] = LIST_MENU_ENTRY_NO_ALT_TEXT;
    }

    for (i = 0; i < FIELD_MENU_ENTRIES_MAX; i++) {
        menuManager->choicesStringsBuffers[i] = String_Init(80, 4);
    }

    *menuManager->selectedOptionPtr = LIST_MENU_NO_SELECTION_YET;
}
