/* JournalPrinter_PrintTrainerEvent: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/journal_display/journal_controller.h"
#include "bg_window.h"
#include "constants/fieldmap.h"
#include "constants/narc.h"
#include "generated/moves.h"
#include "inlines.h"
#include "journal.h"
#include "message.h"
#include "savedata.h"
#include "string_gf.h"
#include "string_template.h"
#include "text.h"
#include "trainer_data.h"

void BufferLandmarkName(StringTemplate *template, u32 idx, enum Move move);
void BufferRivalsName(StringTemplate *template, u32 idx, const SaveData *saveData);
void BufferTrainerName(StringTemplate *template, u32 idx, enum Move move);
u32 MapHeader_GetMapSec(enum MapHeaderID mapHeaderID);
String *NewString_ReadMsgData(const MessageLoader *loader, u32 entryID);
String *ReadMsgData_NewNarc_NewString(enum NarcID narcID, u32 bankID, u32 entryID, u32 heapID);
void StringExpandPlaceholders(const StringTemplate *template, String *dst, const String *fmtString);
u32 StringGetLength(const String *string);
void String_Delete(String *string);
u32 TrainerData_GetAttr(int trainerID, enum TrainerDataParam paramID);

void JournalPrinter_PrintTrainerEvent(JournalManager *journalManager, Window *window)
{
    JournalEntryTrainer journalEntryTrainer;
    String *string;
    u32 length;

    JournalEntry_GetData(journalManager->journalEntry, &journalEntryTrainer, JOURNAL_TRAINER, journalManager->page);

    if (journalEntryTrainer.standard != 0) {
        string = ReadMsgData_NewNarc_NewString(26, 382, MapHeader_GetMapSec(journalEntryTrainer.mapID), 42);
        length = StringGetLength(string);
        String_Delete(string);

        if (TrainerData_GetAttr(journalEntryTrainer.trainerID, 1) == 63) {
            string = NewString_ReadMsgData(journalManager->loader, 56);
            BufferRivalsName(journalManager->template, 1, journalManager->saveData);
            StringExpandPlaceholders(journalManager->template, journalManager->string, string);
            length += StringGetLength(journalManager->string);
            String_Delete(string);
        } else {
            string = ReadMsgData_NewNarc_NewString(26, 559, journalEntryTrainer.trainerID, 42);
            length += StringGetLength(string);
            String_Delete(string);
            BufferTrainerName(journalManager->template, 1, journalEntryTrainer.trainerID);
        }

        if (length <= 14) {
            string = NewString_ReadMsgData(journalManager->loader, 52);
        } else if (length <= 16) {
            string = NewString_ReadMsgData(journalManager->loader, 53);
        } else if (length <= 19) {
            string = NewString_ReadMsgData(journalManager->loader, 54);
        } else {
            string = NewString_ReadMsgData(journalManager->loader, 55);
        }

        BufferLandmarkName(journalManager->template, 0, MapHeader_GetMapSec(journalEntryTrainer.mapID));
        StringExpandPlaceholders(journalManager->template, journalManager->string, string);
        Text_AddPrinterWithParamsAndColor(window, 0, journalManager->string, 0, 96, 255, 0x10200, NULL);
        String_Delete(string);
    }
}
