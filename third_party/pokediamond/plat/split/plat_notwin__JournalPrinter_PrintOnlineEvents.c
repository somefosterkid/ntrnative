/* JournalPrinter_PrintOnlineEvents: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "journal.h"

void JournalPrinter_PrintBattleRoom(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintChattedWithOthers(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintDoubleBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintDrewPictures(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintGotPokemonFromTrade(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintGotPokemonGTS(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintGotPokemonInFriendTrade(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintGreetedInUnionRoom(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintMadePoffins(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintMixMultiBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintMixSingleBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintMixedRecords(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintMultiBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintPlacedInContest(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintSingleBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);
void JournalPrinter_PrintUnionBattleEvent(JournalManager *journalManager, Window *window, JournalEntryOnlineEvent *journalEntry, u8 row);

void JournalPrinter_PrintOnlineEvents(JournalManager *journalManager, Window *window)
{
    JournalEntryOnlineEvent journalEntryOnlineEvents[MAX_JOURNAL_ONLINE_EVENTS];
    u32 i;

    JournalEntry_GetData(journalManager->journalEntry, journalEntryOnlineEvents, JOURNAL_ONLINE_EVENT, journalManager->page);

    for (i = 0; i < MAX_JOURNAL_ONLINE_EVENTS; i++) {
        switch (journalEntryOnlineEvents[i].eventType) {
        case 0:
            return;
        case 1:
            JournalPrinter_PrintSingleBattleEvent(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 2:
            JournalPrinter_PrintDoubleBattleEvent(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 3:
            JournalPrinter_PrintMultiBattleEvent(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 4:
            JournalPrinter_PrintMixSingleBattleEvent(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 5:
            JournalPrinter_PrintMixMultiBattleEvent(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 6:
            JournalPrinter_PrintGreetedInUnionRoom(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 7:
            JournalPrinter_PrintGotPokemonFromTrade(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 8:
            JournalPrinter_PrintDrewPictures(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 9:
            JournalPrinter_PrintGotPokemonInFriendTrade(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 10:
            JournalPrinter_PrintChattedWithOthers(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 11:
            JournalPrinter_PrintUnionBattleEvent(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 12:
            JournalPrinter_PrintMixedRecords(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 13:
            JournalPrinter_PrintPlacedInContest(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 14:
            JournalPrinter_PrintMadePoffins(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 15:
            JournalPrinter_PrintGotPokemonGTS(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        case 16:
            JournalPrinter_PrintBattleRoom(journalManager, window, &journalEntryOnlineEvents[i], i);
            break;
        }
    }
}
