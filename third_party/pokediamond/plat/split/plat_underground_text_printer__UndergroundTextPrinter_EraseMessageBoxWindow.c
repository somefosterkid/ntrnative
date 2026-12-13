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

void UndergroundTextPrinter_EraseMessageBox(UndergroundTextPrinter *textPrinter, enum EraseMessageBoxType type);

void UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundTextPrinter *textPrinter)
{
    UndergroundTextPrinter_EraseMessageBox(textPrinter, CLEAR_WINDOW); // D/P: CLEAR_WINDOW
}
