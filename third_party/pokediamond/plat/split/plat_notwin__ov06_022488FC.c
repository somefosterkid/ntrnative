/* NPCTrade_ReceiveMon: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "party.h"
#include "save_catchrecords.h"
#include "savedata.h"
#include "struct_defs/pokemon.h"

#include "../notwin/ov06_022488FC.h"

Party *SaveArray_Party_Get(SaveData *saveData);

void NPCTrade_ReceiveMon(UnkStruct_ov06_022488FC *arg0, UnkStruct_ov06_022488FC_1 *arg1, s32 arg2) {
    Party_AddPokemonBySlotIndex(SaveArray_Party_Get(arg0->unk_0C), arg2, arg1->unk_04);
    SaveData_UpdateCatchRecords(arg0->unk_0C, arg1->unk_04);
}
