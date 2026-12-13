/* ov56_02212E0C: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "generated/pokemon_data_params.h"
#include "party.h"
#include "pokedex.h"
#include "savedata.h"
#include "struct_defs/pokemon.h"
#include "struct_defs/wi_fi_history.h"
#include "trainer_info.h"
#include "wifi_history_save_data.h"

#include "../notwin/ov56_02212E0C.h"

BOOL NintendoWFC_SetStatusData(const void *statusData, int size);
void NintendoWFC_SetFriendStatusesBuffer(void *buffer, int friendStatusSize);
u32 GetMonData(Pokemon *mon, enum PokemonDataParam param, void *dest);
int Party_GetCount(const Party *party);
Pokemon *Party_GetMonByIndex(const Party *party, int slot);
u8 PlayerProfile_GetLanguage(const TrainerInfo *info);
u32 PlayerProfile_GetTrainerGender(const TrainerInfo *info);
u8 PlayerProfile_GetVersion(const TrainerInfo *info);
BOOL Pokedex_GetNatDexFlag(const Pokedex *pokedex);
Party *SaveArray_Party_Get(SaveData *saveData);
TrainerInfo *Save_PlayerData_GetProfile(SaveData *saveData);
Pokedex *Save_Pokedex_Get(SaveData *saveData);

void ov56_02212E0C(UnkStruct_ov56_02212E0C *arg0, int arg1) {
    TrainerInfo *trainerInfo = Save_PlayerData_GetProfile(arg0->unk_C4);
    Pokedex *pokedex = Save_Pokedex_Get(arg0->unk_C4);
    Party *party = SaveArray_Party_Get(arg0->unk_C4);
    WiFiHistory *wifiHistory = sub_02029AFC(arg0->unk_C4);
    int count = Party_GetCount(party);
    int i;
    Pokemon *mon;

    for (i = 0; i < count; i++) {
        mon = Party_GetMonByIndex(party, i);
        arg0->unk_04->unk_00[i] = GetMonData(mon, MON_DATA_SPECIES, NULL);
        arg0->unk_04->unk_0C[i] = GetMonData(mon, MON_DATA_HELD_ITEM, NULL);
    }
    arg0->unk_04->unk_18 = PlayerProfile_GetVersion(trainerInfo);
    arg0->unk_04->unk_19 = PlayerProfile_GetLanguage(trainerInfo);
    arg0->unk_04->unk_1A = Pokedex_GetNatDexFlag(pokedex);
    arg0->unk_04->unk_1B = arg1;
    arg0->unk_04->unk_1C = 0;
    arg0->unk_04->unk_1D = PlayerProfile_GetAvatar(trainerInfo);
    arg0->unk_04->unk_1E = PlayerProfile_GetTrainerGender(trainerInfo);
    arg0->unk_04->unk_1F = WiFiHistory_GetCountry(wifiHistory);
    arg0->unk_04->unk_20 = WiFiHistory_GetRegion(wifiHistory);
    arg0->unk_04->unk_21 = 1;
    arg0->unk_04->unk_22 = 1;
    NintendoWFC_SetStatusData(arg0->unk_04, sizeof(UnkStruct_ov56_02212E0C_sub));
    NintendoWFC_SetFriendStatusesBuffer(arg0->unk_04 + 1, sizeof(UnkStruct_ov56_02212E0C_sub));
}
