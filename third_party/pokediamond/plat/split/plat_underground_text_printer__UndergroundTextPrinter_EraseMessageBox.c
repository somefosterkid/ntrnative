#include "pch/global_pch.h"
#include "underground/text_printer.h"

#include <nitro.h>
#include <string.h>

#include "bg_window.h"
#include "heap.h"
#include "list_menu.h"
#include "message.h"
#include "render_window.h"
#include "string_gf.h"
#include "sys_task.h"
#include "system.h"
#include "text.h"
#include "trainer_info.h"

enum EraseMessageBoxType {
    CLEAR_MESSAGE_BOX = 0,
    CLEAR_WINDOW,
    CLEAR_WINDOW_SCHEDULE,
};

void UndergroundTextPrinter_EraseMessageBox(UndergroundTextPrinter *textPrinter, enum EraseMessageBoxType type);

extern const ListMenuTemplate sListMenuTemplate;


void UndergroundTextPrinter_SetDummyField(UndergroundTextPrinter *textPrinter);

void UndergroundTextPrinter_EraseMessageBox(UndergroundTextPrinter *textPrinter, enum EraseMessageBoxType type)
{
    if (textPrinter->messageBoxActive) {
        textPrinter->messageBoxActive = FALSE;

        if (textPrinter->printerID < MAX_TEXT_PRINTERS && Text_IsPrinterActive(textPrinter->printerID)) {
            Text_RemovePrinter(textPrinter->printerID);
        }

        if (type == CLEAR_WINDOW) { // D/P: no CLEAR_WINDOW_SCHEDULE case
            Window_EraseMessageBox(&textPrinter->window, FALSE);
            Window_ClearAndCopyToVRAM(&textPrinter->window);
            Window_Remove(&textPrinter->window);
        } else {
            Window_EraseMessageBox(&textPrinter->window, TRUE);
        }

        textPrinter->printerID = MAX_TEXT_PRINTERS;

        if (textPrinter->sysTask != NULL) {
            SysTask_Done(textPrinter->sysTask);
            textPrinter->sysTask = NULL;
        }

        if (textPrinter->callback) {
            textPrinter->callback(textPrinter->callbackParam);
        }
    }
}

void UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundTextPrinter *textPrinter);
