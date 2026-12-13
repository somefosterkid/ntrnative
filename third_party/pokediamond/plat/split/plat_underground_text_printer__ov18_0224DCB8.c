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

const ListMenuTemplate *UndergroundTextPrinter_GetListMenuTemplate(void);

UndergroundTextPrinter *UndergroundTextPrinter_New(int bankID, enum HeapID heapID, BgConfig *bgConfig, int renderDelay, int stringSize);

void UndergroundTextPrinter_Free(UndergroundTextPrinter *textPrinter);

void UndergroundTextPrinter_ChangeMessageLoaderBank(UndergroundTextPrinter *textPrinter, int bankID, enum MessageLoaderMode loaderMode);

void UndergroundTextPrinter_SetBackground(UndergroundTextPrinter *textPrinter, BgConfig *bgConfig, u16 messageBoxTile, u16 windowBaseTile);

MessageLoader *UndergroundTextPrinter_GetMessageLoader(UndergroundTextPrinter *textPrinter);

void UndergroundTextPrinter_EraseMessageBoxOnAPressTask(SysTask *sysTask, void *data);

String *UndergroundTextPrinter_GetString(UndergroundTextPrinter *textPrinter);

int UndergroundTextPrinter_AddPrinter(UndergroundTextPrinter *textPrinter, BOOL sysTaskManaged, UndergroundTextPrinterCallback callback, int callbackParam);

int UndergroundTextPrinter_PrintText(UndergroundTextPrinter *textPrinter, int entryID, BOOL sysTaskManaged, UndergroundTextPrinterCallback callback)
{
    MessageLoader_GetString(textPrinter->msgLoader, entryID, textPrinter->mainString);
    return UndergroundTextPrinter_AddPrinter(textPrinter, sysTaskManaged, callback, 0);
}

int UndergroundTextPrinter_PrintTextInstant(UndergroundTextPrinter *textPrinter, int entryID, BOOL sysTaskManaged, UndergroundTextPrinterCallback callback)
{
    int renderDelayBackup = textPrinter->renderDelay;
    textPrinter->renderDelay = TEXT_SPEED_INSTANT;

    int printerID = UndergroundTextPrinter_PrintText(textPrinter, entryID, sysTaskManaged, callback);
    textPrinter->printerID = MAX_TEXT_PRINTERS;
    textPrinter->renderDelay = renderDelayBackup;

    return printerID;
}

int UndergroundTextPrinter_PrintTextWithCallbackParam(UndergroundTextPrinter *textPrinter, int entryID, BOOL sysTaskManaged, UndergroundTextPrinterCallback callback, int callbackParam)
{
    MessageLoader_GetString(textPrinter->msgLoader, entryID, textPrinter->mainString);
    return UndergroundTextPrinter_AddPrinter(textPrinter, sysTaskManaged, callback, callbackParam);
}

void UndergroundTextPrinter_SetDummyField(UndergroundTextPrinter *textPrinter);

void UndergroundTextPrinter_EraseMessageBox(UndergroundTextPrinter *textPrinter, enum EraseMessageBoxType type);

void UndergroundTextPrinter_EraseMessageBoxWindow(UndergroundTextPrinter *textPrinter);

void UndergroundTextPrinter_SetPlayerNameIndex1(UndergroundTextPrinter *textPrinter, TrainerInfo *trainerInfo);

void UndergroundTextPrinter_SetPlayerNameIndex0(UndergroundTextPrinter *textPrinter, TrainerInfo *trainerInfo);

void UndergroundTextPrinter_SetUndergroundItemNameWithArticle(UndergroundTextPrinter *textPrinter, int item);

void UndergroundTextPrinter_SetUndergroundTrapName(UndergroundTextPrinter *textPrinter, int trap);

void UndergroundTextPrinter_SetUndergroundQuestion(UndergroundTextPrinter *textPrinter, int question);

void UndergroundTextPrinter_SetUndergroundAnswer(UndergroundTextPrinter *textPrinter, int answer);

void UndergroundTextPrinter_SetUndergroundAnswerWithIndex(UndergroundTextPrinter *textPrinter, int index, int answer);

void UndergroundTextPrinter_SetUndergroundGoodsName(UndergroundTextPrinter *textPrinter, enum Good goodID);

void UndergroundTextPrinter_SetSingleDigitNumber(UndergroundTextPrinter *textPrinter, int index, int num);

void UndergroundTextPrinter_SetTwoDigitNumber(UndergroundTextPrinter *textPrinter, int num);

void UndergroundTextPrinter_SetTwoDigitNumberWithIndex(UndergroundTextPrinter *textPrinter, int index, int num);

void UndergroundTextPrinter_SetNumber(UndergroundTextPrinter *textPrinter, int num);

void UndergroundTextPrinter_SetUndergroundItemName(UndergroundTextPrinter *textPrinter, int index, int itemID);

void UndergroundTextPrinter_SetUndergroundTrapNameWithIndex(UndergroundTextPrinter *textPrinter, int index, enum Trap trapID);

void UndergroundTextPrinter_SetGoodNameWithIndex(UndergroundTextPrinter *textPrinter, int index, enum Good goodID);

void UndergroundTextPrinter_SetUndergroundItemNameWithArticleWithIndex(UndergroundTextPrinter *textPrinter, int index, int itemID);

void UndergroundTextPrinter_SetUndergroundTrapNameWithArticle(UndergroundTextPrinter *textPrinter, int index, enum Trap trapID);

void UndergroundTextPrinter_CapitalizeArgAtIndex(UndergroundTextPrinter *textPrinter, int index);

void UndergroundTextPrinter_RemovePrinter(UndergroundTextPrinter *textPrinter);

BOOL UndergroundTextPrinter_IsPrinterActive(UndergroundTextPrinter *textPrinter);

void UndergroundTextPrinter_ClearPrinterID(UndergroundTextPrinter *textPrinter);
