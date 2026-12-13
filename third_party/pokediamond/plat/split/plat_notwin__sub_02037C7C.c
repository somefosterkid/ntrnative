/* sub_02037C7C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "applications/pokemon_summary_screen/main.h"
#include "dexmode_checker.h"
#include "heap.h"
#include "nitro/mi/memory.h"
#include "party.h"
#include "ribbon_save_data.h"
#include "save_player.h"
#include "savedata.h"

#include "../notwin/sub_02037C7C.h"

int Party_GetCount(const Party *party);
u32 SaveArray_IsNatDexEnabled(SaveData *saveData);
struct Options *Save_PlayerData_GetOptionsAddr(SaveData *saveData);
Party *SaveArray_Party_Get(SaveData *saveData);

extern u8 UNK_020F2BD0;

PokemonSummary *sub_02037C7C(UnkStruct_sub_02037C7C *arg0, u32 arg1, u8 arg2) {
    PokemonSummary *temp_r0;
    SaveData *temp_r5;

    temp_r5 = arg0->unk_0C;
    temp_r0 = Heap_AllocAtEnd(arg1, 0x30U);
    MI_CpuFill8(temp_r0, 0U, 0x30U);
    temp_r0->options = Save_PlayerData_GetOptionsAddr(temp_r5);
    temp_r0->monData = SaveArray_Party_Get(temp_r5);
    temp_r0->dataType = 1;
    temp_r0->monIndex = 0;
    temp_r0->monMax = (u8) Party_GetCount(temp_r0->monData);
    temp_r0->move = 0;
    temp_r0->mode = arg2;
    temp_r0->dexMode = SaveArray_IsNatDexEnabled(temp_r5);
    temp_r0->showContest = PokemonSummaryScreen_ShowContestData(temp_r5);
    temp_r0->specialRibbons = SaveData_GetRibbons(temp_r5);
    PokemonSummaryScreen_FlagVisiblePages(temp_r0, &UNK_020F2BD0);
    PokemonSummaryScreen_SetPlayerProfile(temp_r0, SaveData_GetTrainerInfo(temp_r5));
    return temp_r0;
}
