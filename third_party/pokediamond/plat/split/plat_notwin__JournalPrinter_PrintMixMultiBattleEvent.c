/* JournalPrinter_PrintMixMultiBattleEvent: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "font.h"
#include "journal.h"
#include "message.h"
#include "nitro/fs/archive.h"
#include "string_gf.h"
#include "string_template.h"
#include "struct_defs/species.h"
#include "text.h"

void JournalPrinter_SetPlayerOrPokemonName(JournalManager *journalManager, u16 *name, u8 unused, u8 idx);

void JournalPrinter_PrintMixMultiBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntryOnlineEvent, u8 row) {
    String *string;

    switch (journalEntryOnlineEvent->result) {
    case 0:
        string = MessageLoader_GetNewString(journalManager->loader, 69);
        break;
    case 1:
        string = MessageLoader_GetNewString(journalManager->loader, 70);
        break;
    case 2:
        string = MessageLoader_GetNewString(journalManager->loader, 71);
        break;
    }

    JournalPrinter_SetPlayerOrPokemonName(journalManager, journalEntryOnlineEvent->playerName1, journalEntryOnlineEvent->unused1, 0);
    JournalPrinter_SetPlayerOrPokemonName(journalManager, journalEntryOnlineEvent->playerName2, journalEntryOnlineEvent->unused2, 1);
    StringTemplate_Format(journalManager->template, journalManager->string, string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, journalManager->string, 0, 112 + row * 16, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
}
