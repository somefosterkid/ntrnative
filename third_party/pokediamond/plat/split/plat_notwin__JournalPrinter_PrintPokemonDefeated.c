/* JournalPrinter_PrintPokemonDefeated: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "font.h"
#include "journal.h"
#include "message.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"

void JournalPrinter_SetSpeciesName(JournalManager *journalManager, u16 species, u8 gender, u8 idx);

void JournalPrinter_PrintPokemonDefeated(JournalManager *journalManager, Window *window, JournalEntryMon *journalEntryMon) {
    String *string;

    switch (journalEntryMon->stringVariant) {
    case 0:
        string = MessageLoader_GetNewString(journalManager->loader, 48);
        break;
    case 1:
        string = MessageLoader_GetNewString(journalManager->loader, 49);
        break;
    default:
        if (journalEntryMon->gender == 0) {
            string = MessageLoader_GetNewString(journalManager->loader, 50);
        } else if (journalEntryMon->gender == 1) {
            string = MessageLoader_GetNewString(journalManager->loader, 51);
        } else {
            string = MessageLoader_GetNewString(journalManager->loader, 48);
        }
    }

    JournalPrinter_SetSpeciesName(journalManager, journalEntryMon->species, journalEntryMon->gender, 0);
    StringTemplate_SetTimeOfDay(journalManager->template, 1, journalEntryMon->timeOfDay);

    StringTemplate_Format(journalManager->template, journalManager->string, string);
    Text_AddPrinterWithParamsAndColor(window, FONT_SYSTEM, journalManager->string, 0, 80, TEXT_SPEED_NO_TRANSFER, TEXT_COLOR(1, 2, 0), NULL);
    String_Free(string);
}
