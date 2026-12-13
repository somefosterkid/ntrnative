/* sub_0203842C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_system.h"
#include "game_options.h"
#include "game_records.h"
#include "heap.h"
#include "journal.h"
#include "overlay_manager.h"
#include "save_player.h"
#include "savedata.h"

#include "../notwin/sub_020383F8.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

extern ApplicationManagerTemplate UNK_020F2D04;

void *sub_0203842C(FieldSystem *fieldSystem) {
    UnkStruct_sub_0203842C *temp_r0;

    temp_r0 = Heap_Alloc(0xBU, sizeof(UnkStruct_sub_0203842C));
    temp_r0->unk_00 = (SaveData *) fieldSystem->saveData;
    temp_r0->unk_04 = fieldSystem->unk_80;
    temp_r0->unk_08 = Save_PlayerData_GetOptionsAddr(fieldSystem->saveData);
    temp_r0->unk_0C = SaveData_GetGameRecords(fieldSystem->saveData);
    temp_r0->unk_10 = (JournalEntry *) fieldSystem->journalEntry;
    FieldSystem_StartChildProcess(fieldSystem, &UNK_020F2D04, temp_r0);
    return temp_r0;
}
