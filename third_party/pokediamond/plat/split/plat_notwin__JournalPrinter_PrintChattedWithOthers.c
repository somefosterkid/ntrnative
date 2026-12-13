/* JournalPrinter_PrintChattedWithOthers: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "font.h"
#include "journal.h"
#include "message.h"
#include "string_gf.h"
#include "text.h"

void JournalPrinter_PrintChattedWithOthers(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntryOnlineEvent, u8 row) {
    String *string = MessageLoader_GetNewString(journalManager->loader, 76);

    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, string, 0, 112 + row * 16, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
}
