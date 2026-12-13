/* RoamerAfterBattle_UpdateRoamers: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c+ccfix), matched to the D/P asm by tools/dp/dpmatch.py */
#include "error_handling.h"
#include "generated/pokemon_data_params.h"
#include "math_util.h"
#include "party.h"
#include "pokemon.h"
#include "savedata.h"
#include "special_encounter.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/special_encounter.h"
#include "dp_mon_data.h"

#include "../notwin/ov06_02248724.h"

Roamer *GetBattledRoamer(SpecialEncounter *, u32);
s32 MoveRoamersOffMap(SpecialEncounter *, s32);

void RoamerAfterBattle_UpdateRoamers(UnkStruct_RoamerAfterBattle_UpdateRoamers_1 *arg0, UnkStruct_RoamerAfterBattle_UpdateRoamers *arg1) {
    Roamer *sp4;
    UnkStruct_RoamerAfterBattle_UpdateRoamers_2 *sp0;
    Pokemon *temp_r6;
    Roamer *temp_r0;
    SpecialEncounter *temp_r7;
    s32 temp_r0_2;
    u16 temp_r4;
    u16 temp_r4_2;
    u8 temp_r6_2;

    sp0 = (struct UnkStruct_RoamerAfterBattle_UpdateRoamers_2 *)arg1;
    temp_r6 = Party_GetPokemonBySlotIndex(arg1->unk_08, 0);
    temp_r7 = SaveData_GetSpecialEncounters(arg0->unk_0C);
    temp_r0 = GetBattledRoamer(temp_r7, Pokemon_GetValue(temp_r6, MON_DATA_SPECIES, NULL));
    sp4 = temp_r0;
    if (temp_r0 != NULL) {
        temp_r4 = (u16) Pokemon_GetValue(temp_r6, MON_DATA_HP, NULL);
        temp_r6_2 = (u8) Pokemon_GetValue(temp_r6, MON_DATA_STATUS, NULL);
        temp_r0_2 = sp0->unk_14;
        if (((temp_r0_2 == 1) && (temp_r4 == 0)) || (temp_r0_2 == 4)) {
            SpecialEncounter_ZeroRoamerData(&sp4);
        } else {
            Roamer_SetData(sp4, 5U, (u32) temp_r4);
            Roamer_SetData(sp4, 7U, (u32) temp_r6_2);
        }
        MoveRoamersOffMap(temp_r7, *arg0->unk_1C);
        return;
    }
    temp_r4_2 = (u16) ((s32) LCRNG_Next() / 656);
    if ((u32) temp_r4_2 >= 0x64U) {
        ErrorHandling_AssertFail();
    }
    if ((u32) temp_r4_2 < 0x1EU) {
        MoveRoamersOffMap(temp_r7, *arg0->unk_1C);
    }
}
