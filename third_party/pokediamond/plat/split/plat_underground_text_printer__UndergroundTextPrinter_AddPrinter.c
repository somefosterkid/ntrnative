#include "pch/global_pch.h"
#include "underground/text_printer.h"
#include "underground/manager.h"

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

String *UndergroundTextPrinter_GetString(UndergroundTextPrinter *textPrinter);

enum EraseMessageBoxType {
    CLEAR_MESSAGE_BOX = 0,
    CLEAR_WINDOW,
    CLEAR_WINDOW_SCHEDULE,
};

void UndergroundTextPrinter_EraseMessageBox(UndergroundTextPrinter *textPrinter, enum EraseMessageBoxType type);

extern const ListMenuTemplate sListMenuTemplate;


void UndergroundTextPrinter_EraseMessageBoxOnAPressTask(SysTask *sysTask, void *data);

int UndergroundTextPrinter_AddPrinter(UndergroundTextPrinter *textPrinter, BOOL sysTaskManaged, UndergroundTextPrinterCallback callback, int callbackParam)
{
    UndergroundTextPrinter_EraseMessageBox(textPrinter, CLEAR_MESSAGE_BOX);
    UndergroundMan_RemovePrinters();

    if (!Window_IsInUse(&textPrinter->window)) {
        Window_Add(textPrinter->bgConfig, &textPrinter->window, BG_LAYER_MAIN_3, 2, 19, 27, 4, 12, UG_TEXT_BASE_TILE_MESSAGE_WINDOW); // D/P: fixed tiles, no struct field
    }

    Window_FillTilemap(&textPrinter->window, 15);
    Window_DrawMessageBoxWithScrollCursor(&textPrinter->window, TRUE, UG_TEXT_BASE_TILE_MESSAGE_BOX, 10);

    if (sysTaskManaged) {
        textPrinter->sysTask = SysTask_Start(UndergroundTextPrinter_EraseMessageBoxOnAPressTask, textPrinter, 100);
    }

    textPrinter->messageBoxActive = TRUE;
    textPrinter->dummy = FALSE;

    String *string = UndergroundTextPrinter_GetString(textPrinter);

    textPrinter->printerID = Text_AddPrinterWithParams(&textPrinter->window, FONT_MESSAGE, string, 0, 0, textPrinter->renderDelay, NULL);
    textPrinter->callback = callback;
    textPrinter->callbackParam = callbackParam;

    return textPrinter->printerID;
}
