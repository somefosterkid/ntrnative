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


UndergroundTextPrinter *UndergroundTextPrinter_New(int bankID, enum HeapID heapID, BgConfig *bgConfig, int renderDelay, int stringSize)
{
    int size = stringSize;
    UndergroundTextPrinter *textPrinter = Heap_Alloc(heapID, sizeof(UndergroundTextPrinter));

    MI_CpuClear8(textPrinter, sizeof(UndergroundTextPrinter));

    if (size == 0) {
        size = 230;
    }

    textPrinter->mainString = String_Init(size, heapID);
    textPrinter->formatString = String_Init(size, heapID);
    textPrinter->template = StringTemplate_Default(heapID);
    textPrinter->bankID = bankID;
    textPrinter->msgLoader = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, bankID, heapID);
    textPrinter->heapID = heapID;
    textPrinter->bgConfig = bgConfig;

    Window_Init(&textPrinter->window);

    textPrinter->messageBoxActive = FALSE;
    textPrinter->formattingNeeded = FALSE;
    textPrinter->sysTask = NULL;
    textPrinter->renderDelay = renderDelay;

    return textPrinter;
}
