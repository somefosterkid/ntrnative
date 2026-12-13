#define DP_TEXT_BANK_POKEMON_SUMMARY_SCREEN 404 // msg.narc index of this bank in D/P (Platinum: TEXT_BANK_POKEMON_SUMMARY_SCREEN)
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

PokemonInfoDisplayStruct *sub_0207FD00(Pokemon *param0, BOOL param1, enum HeapID heapID)
{
    PokemonInfoDisplayStruct *v0 = Heap_Alloc(heapID, sizeof(PokemonInfoDisplayStruct));
    v0->heapID = heapID;
    v0->unk_04 = MessageLoader_Init(MSG_LOADER_LOAD_ON_DEMAND, NARC_INDEX_MSGDATA__PL_MSG, DP_TEXT_BANK_POKEMON_SUMMARY_SCREEN, heapID); // D/P passes the heapID argument
    v0->unk_08 = StringTemplate_New(9, 32, v0->heapID);
    v0->unk_0C = param0;
    v0->unk_10 = param1;

    {
        v0->unk_14.unk_00 = 0;
        v0->unk_14.unk_04 = NULL;

        v0->unk_1C.unk_00 = 0;
        v0->unk_1C.unk_04 = NULL;

        v0->unk_24.unk_00 = 0;
        v0->unk_24.unk_04 = NULL;

        v0->unk_2C.unk_00 = 0;
        v0->unk_2C.unk_04 = NULL;

        v0->unk_34.unk_00 = 0;
        v0->unk_34.unk_04 = NULL;
    }

    switch (DeterminePokemonStatus(v0->unk_0C, v0->unk_10, v0->heapID)) {
    case 0:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 49);

        v0->unk_24.unk_00 = 6;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 7;
        InitializeFlavorAffinityString(v0);
        break;
    case 1:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 50);

        v0->unk_24.unk_00 = 6;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 7;
        InitializeFlavorAffinityString(v0);
        break;
    case 2:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 51);

        v0->unk_24.unk_00 = 6;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 7;
        InitializeFlavorAffinityString(v0);
        break;
    case 3:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 52);

        v0->unk_24.unk_00 = 8;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 9;
        InitializeFlavorAffinityString(v0);
        break;
    case 4:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 53);

        v0->unk_24.unk_00 = 8;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 9;
        InitializeFlavorAffinityString(v0);
        break;
    case 5:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 54);

        v0->unk_24.unk_00 = 8;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 9;
        InitializeFlavorAffinityString(v0);
        break;
    case 6:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 55);

        v0->unk_24.unk_00 = 8;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 9;
        InitializeFlavorAffinityString(v0);
        break;
    case 7:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 56);

        v0->unk_24.unk_00 = 7;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 8;
        InitializeFlavorAffinityString(v0);
        break;
    case 8:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 57);

        v0->unk_24.unk_00 = 7;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 8;
        InitializeFlavorAffinityString(v0);
        break;
    case 9:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 58);

        v0->unk_24.unk_00 = 9;
        InitializeIVsString(v0);
        break;
    case 10:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 59);

        v0->unk_24.unk_00 = 9;
        InitializeIVsString(v0);
        break;
    case 11:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 60);

        v0->unk_24.unk_00 = 9;
        InitializeIVsString(v0);
        break;
    case 12:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 61);

        v0->unk_24.unk_00 = 9;
        InitializeIVsString(v0);
        break;
    case 13:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 62);

        v0->unk_24.unk_00 = 9;
        InitializeIVsString(v0);
        break;
    case 14:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializePokemonMetInfoString(v0, 63);

        v0->unk_24.unk_00 = 9;
        InitializeIVsString(v0);
        break;
    case 15:
        v0->unk_14.unk_00 = 1;
        InitializeNatureRelatedString(v0);

        v0->unk_1C.unk_00 = 2;
        InitializeAlternateMetInfoString(v0, 64);

        v0->unk_24.unk_00 = 6;
        InitializeIVsString(v0);

        v0->unk_2C.unk_00 = 7;
        InitializeFlavorAffinityString(v0);
        break;
    case 16:
        v0->unk_1C.unk_00 = 1;
        InitializeSpecialMetInfoString(v0, 101, 0);

        v0->unk_34.unk_00 = 6;
        InitializeFriendshipLevelString(v0);
        break;
    case 17:
        v0->unk_1C.unk_00 = 1;
        InitializeSpecialMetInfoString(v0, 102, 1);

        v0->unk_34.unk_00 = 6;
        InitializeFriendshipLevelString(v0);
        break;
    case 18:
        v0->unk_1C.unk_00 = 1;
        InitializeSpecialMetInfoString(v0, 103, 0);

        v0->unk_34.unk_00 = 6;
        InitializeFriendshipLevelString(v0);
        break;
    case 19:
        v0->unk_1C.unk_00 = 1;
        InitializeSpecialMetInfoString(v0, 103, 1);

        v0->unk_34.unk_00 = 6;
        InitializeFriendshipLevelString(v0);
        break;
    case 20:
        v0->unk_1C.unk_00 = 1;
        InitializeSpecialMetInfoString(v0, 104, 0);

        v0->unk_34.unk_00 = 6;
        InitializeFriendshipLevelString(v0);
        break;
    }

    return v0;
}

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

void UpdateBoxMonStatusAndTrainerInfo(BoxPokemon *boxMon, TrainerInfo *trainerInfo, int sel, int metLocation, enum HeapID heapID);

void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *trainerInfo, enum HeapID heapID);

void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch);

void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);

void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);

void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);
