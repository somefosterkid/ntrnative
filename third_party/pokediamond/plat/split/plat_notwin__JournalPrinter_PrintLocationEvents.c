/* JournalPrinter_PrintLocationEvents: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "journal.h"

void JournalPrinter_PrintArrivedInLocation(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintBeatChampion(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintBeatEliteFourMember(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintBeatGymLeader(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintDidBusinessAtMart(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintGameCorner(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintGymWasTooTough(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintItemWasObtained(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintLeftBuilding(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintLeftCave(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintLeftResearchLab(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintLotsOfShoppingAtMart(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintRestedAtHome(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintSafariGame(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintShoppedAtMart(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintSoldALittleAtMart(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintSoldALotAtMart(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintUsedCut(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintUsedFlash(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintUsedPCBox(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintUsedStrength(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintUsedSurf(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void JournalPrinter_PrintUsedWaterfall(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8A3C(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8A98(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8B50(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8BAC(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8C64(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8CC0(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8DD4(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8E10(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8E4C(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8E88(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);
void ov67_021D8EC4(JournalManager *journalManager, Window *window, JournalEntryLocationEvent *journalEntry, u8 row);

void JournalPrinter_PrintLocationEvents(JournalManager *journalManager, Window *window)
{
    JournalEntryLocationEvent journalEntryLocationEvents[MAX_JOURNAL_LOCATION_EVENTS];
    u32 i;

    JournalEntry_GetData(journalManager->journalEntry, journalEntryLocationEvents, JOURNAL_LOCATION, journalManager->page);

    for (i = 0; i < MAX_JOURNAL_LOCATION_EVENTS; i++) {
        switch (journalEntryLocationEvents[i].eventType) {
        case 0:
            return;
        case 1:
            JournalPrinter_PrintRestedAtHome(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 2:
            JournalPrinter_PrintLeftResearchLab(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 3:
            JournalPrinter_PrintUsedPCBox(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 4:
            JournalPrinter_PrintShoppedAtMart(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 5:
            JournalPrinter_PrintLotsOfShoppingAtMart(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 6:
            JournalPrinter_PrintSoldALittleAtMart(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 7:
            JournalPrinter_PrintSoldALotAtMart(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 8:
            JournalPrinter_PrintDidBusinessAtMart(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 9:
            JournalPrinter_PrintGymWasTooTough(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 10:
            JournalPrinter_PrintBeatGymLeader(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 11:
            JournalPrinter_PrintBeatEliteFourMember(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 12:
            JournalPrinter_PrintBeatChampion(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 13:
            JournalPrinter_PrintArrivedInLocation(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 14:
            JournalPrinter_PrintLeftCave(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 15:
            JournalPrinter_PrintLeftBuilding(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 16:
            JournalPrinter_PrintGameCorner(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 17:
            JournalPrinter_PrintSafariGame(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 18:
            JournalPrinter_PrintItemWasObtained(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 24:
            JournalPrinter_PrintUsedCut(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 19:
            ov67_021D8A3C(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 20:
            ov67_021D8A98(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 23:
            JournalPrinter_PrintUsedStrength(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 22:
            ov67_021D8B50(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 21:
            ov67_021D8BAC(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 26:
            JournalPrinter_PrintUsedSurf(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 25:
            ov67_021D8C64(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 27:
            ov67_021D8CC0(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 28:
            JournalPrinter_PrintUsedWaterfall(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 29:
            JournalPrinter_PrintUsedFlash(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 30:
            ov67_021D8DD4(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 33:
            ov67_021D8E10(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 32:
            ov67_021D8E4C(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 34:
            ov67_021D8E88(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        case 35:
            ov67_021D8EC4(journalManager, window, &journalEntryLocationEvents[i], i);
            break;
        }
    }
}
