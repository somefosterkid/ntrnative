#include "pch/global_pch.h"
#define BoxPokemon_GetValue GetBoxMonData
#define BoxPokemon_SetValue SetBoxMonData
#define sub_0207884C sub_0206A9AC
#include "unk_02092494.h"

#include <nitro.h>

#include "constants/versions.h"

#include "struct_defs/struct_02090800.h"

#include "heap.h"
#include "message.h"
#include "pokemon.h"
#include "rtc.h"
#include "string_gf.h"
#include "string_template.h"
#include "trainer_info.h"
#include "unk_02017038.h"

int DeterminePokemonStatus(Pokemon *param0, BOOL param1, int param2);
void InitializeNatureRelatedString(PokemonInfoDisplayStruct *param0);
void InitializePokemonMetInfoString(PokemonInfoDisplayStruct *param0, int param1);
void InitializeAlternateMetInfoString(PokemonInfoDisplayStruct *param0, int param1);
void InitializeSpecialMetInfoString(PokemonInfoDisplayStruct *param0, int param1, int param2);
void InitializeIVsString(PokemonInfoDisplayStruct *param0);
void InitializeFlavorAffinityString(PokemonInfoDisplayStruct *param0);
void InitializeFriendshipLevelString(PokemonInfoDisplayStruct *param0);
void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *param1, enum HeapID heapID);
void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch);
void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);
void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);
void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);

PokemonInfoDisplayStruct *sub_02092494(Pokemon *param0, BOOL param1, enum HeapID heapID);

void sub_0209282C(PokemonInfoDisplayStruct *param0);

void InitializeNatureRelatedString(PokemonInfoDisplayStruct *param0);

void InitializePokemonMetInfoString(PokemonInfoDisplayStruct *param0, int param1);

void InitializeAlternateMetInfoString(PokemonInfoDisplayStruct *param0, int param1);

void InitializeSpecialMetInfoString(PokemonInfoDisplayStruct *param0, int param1, int param2);

extern const u16 Unk_020F5578[6][5];

void InitializeIVsString(PokemonInfoDisplayStruct *param0);

extern const u16 Unk_020F556C[6];

void InitializeFlavorAffinityString(PokemonInfoDisplayStruct *param0);

void InitializeFriendshipLevelString(PokemonInfoDisplayStruct *param0);

int DeterminePokemonStatus(Pokemon *param0, BOOL param1, int param2);

void UpdateMonStatusAndTrainerInfo(Pokemon *mon, TrainerInfo *trainerInfo, int sel, int metLocation, enum HeapID heapID);

void UpdateBoxMonStatusAndTrainerInfo(BoxPokemon *boxMon, TrainerInfo *trainerInfo, int sel, int metLocation, enum HeapID heapID)
{
    switch (sel) {
    case 0:
        if (metLocation > (SpecialMetLoc_GetId(1, 0))) {
            metLocation = 0;
        }

        if (BoxPokemon_GetValue(boxMon, MON_DATA_IS_EGG, NULL) == FALSE) {
            BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
            BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, TRUE);
            BoxPokemon_SetMetLevelToCurrentLevel(boxMon);
        } else {
            BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, FALSE);
            BoxPokemon_ResetMetLocationAndDate(boxMon, TRUE);
        }

        AssignTrainerInfoToBoxPokemon(boxMon, trainerInfo, heapID);
        break;
    case 1:
        if (BoxPokemon_GetValue(boxMon, MON_DATA_IS_EGG, NULL) == FALSE) {
            BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
            BoxPokemon_SetMetLocationAndDate(boxMon, (SpecialMetLoc_GetId(1, 1)), TRUE);
            BoxPokemon_SetMetLevelToCurrentLevel(boxMon);
        } else {
            BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
            BoxPokemon_SetMetLocationAndDate(boxMon, (SpecialMetLoc_GetId(1, 1)), TRUE);
        }
        break;
    case 2:
        BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
        BoxPokemon_SetMetLocationAndDate(boxMon, (SpecialMetLoc_GetId(0, 55)), TRUE);
        BoxPokemon_SetMetLevelToCurrentLevel(boxMon);
        break;
    case 3:
        BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, FALSE);
        BoxPokemon_ResetMetLocationAndDate(boxMon, TRUE);
        AssignTrainerInfoToBoxPokemon(boxMon, trainerInfo, heapID);
        break;
    case 4:
        if (sub_0207884C(boxMon, trainerInfo, heapID) == 1) {
            if (BoxPokemon_GetValue(boxMon, MON_DATA_IS_EGG, NULL) == FALSE) {
                BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
                BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, TRUE);
                BoxPokemon_SetMetLevelToCurrentLevel(boxMon);
            } else {
                BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, FALSE);
                BoxPokemon_ResetMetLocationAndDate(boxMon, TRUE);
            }
        } else {
            if (BoxPokemon_GetValue(boxMon, MON_DATA_IS_EGG, NULL) == FALSE) {
                BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
                BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, TRUE);
                BoxPokemon_SetMetLevelToCurrentLevel(boxMon);
            } else {
                BoxPokemon_ResetMetLocationAndDate(boxMon, FALSE);
                BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, TRUE);
            }
        }

        BoxPokemon_SetFatefulEncounterFlag(boxMon);
        break;
    case 5:
        if (BoxPokemon_GetValue(boxMon, MON_DATA_IS_EGG, NULL) == 0) {
            (void)0;
        } else {
            BoxPokemon_SetMetLocationAndDate(boxMon, (SpecialMetLoc_GetId(1, 2)), TRUE);
        }
        break;
    case 6:
        if (metLocation > (SpecialMetLoc_GetId(1, 0))) {
            metLocation = 0;
        }

        if (sub_0207884C(boxMon, trainerInfo, heapID) == 0) {
            {
                int v0;

                v0 = BoxPokemon_GetValue(boxMon, MON_DATA_MET_LOCATION, NULL);
                BoxPokemon_SetValue(boxMon, MON_DATA_EGG_LOCATION, &v0);

                v0 = BoxPokemon_GetValue(boxMon, MON_DATA_MET_YEAR, NULL);
                BoxPokemon_SetValue(boxMon, MON_DATA_EGG_YEAR, &v0);

                v0 = BoxPokemon_GetValue(boxMon, MON_DATA_MET_MONTH, NULL);
                BoxPokemon_SetValue(boxMon, MON_DATA_EGG_MONTH, &v0);

                v0 = BoxPokemon_GetValue(boxMon, MON_DATA_MET_DAY, NULL);
                BoxPokemon_SetValue(boxMon, MON_DATA_EGG_DAY, &v0);
            }
        }

        BoxPokemon_SetMetLocationAndDate(boxMon, metLocation, TRUE);
        AssignTrainerInfoToBoxPokemon(boxMon, trainerInfo, heapID);
        break;
    }
}

void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *trainerInfo, enum HeapID heapID);

void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch);

void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);

void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);

void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);
