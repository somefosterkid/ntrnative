/* sub_020383F8: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "field/field_system.h"
#include "field_system.h"
#include "game_options.h"
#include "heap.h"
#include "journal.h"
#include "overlay_manager.h"
#include "save_player.h"

#include "../notwin/sub_020383F8.h"

struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);

extern ApplicationManagerTemplate UNK_020F2C94;

void sub_020383F8(FieldSystem *fieldSystem) {
    UnkStruct_sub_020383F8 *temp_r0;

    temp_r0 = Heap_Alloc(0x20U, sizeof(UnkStruct_sub_020383F8));
    temp_r0->unk_00 = fieldSystem->unk_80;
    temp_r0->unk_04 = (JournalEntry *) fieldSystem->journalEntry;
    temp_r0->unk_08 = Save_PlayerData_GetOptionsAddr(fieldSystem->saveData);
    FieldSystem_StartChildProcess(fieldSystem, &UNK_020F2C94, temp_r0);
}
