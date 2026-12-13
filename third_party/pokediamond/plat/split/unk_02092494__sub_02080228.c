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

static int DeterminePokemonStatus(Pokemon *param0, BOOL param1, int param2);
static void InitializeNatureRelatedString(PokemonInfoDisplayStruct *param0);
static void InitializePokemonMetInfoString(PokemonInfoDisplayStruct *param0, int param1);
void sub_02080228(PokemonInfoDisplayStruct *param0, int param1);
static void InitializeSpecialMetInfoString(PokemonInfoDisplayStruct *param0, int param1, int param2);
static void InitializeIVsString(PokemonInfoDisplayStruct *param0);
static void InitializeFlavorAffinityString(PokemonInfoDisplayStruct *param0);
static void InitializeFriendshipLevelString(PokemonInfoDisplayStruct *param0);
static void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *param1, enum HeapID heapID);
static void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch);
static void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);
static void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);
static void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);

PokemonInfoDisplayStruct *sub_02092494(Pokemon *param0, BOOL param1, enum HeapID heapID);

void sub_0209282C(PokemonInfoDisplayStruct *param0);

void InitializeNatureRelatedString(PokemonInfoDisplayStruct *param0);

void InitializePokemonMetInfoString(PokemonInfoDisplayStruct *param0, int param1);

void sub_02080228(PokemonInfoDisplayStruct *param0, int param1)
{
    String *v0 = String_Init((((2 * 18) * 2) * 4), param0->heapID);

    param0->unk_1C.unk_04 = String_Init((((2 * 18) * 2) * 4), param0->heapID);

    MessageLoader_GetString(param0->unk_04, param1, v0);
    StringTemplate_SetNumber(param0->unk_08, 0, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_YEAR, NULL), 2, 2, 1);
    StringTemplate_SetMonthName(param0->unk_08, 1, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_MONTH, NULL));
    StringTemplate_SetNumber(param0->unk_08, 2, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_DAY, NULL), 2, 0, 1);
    StringTemplate_SetNumber(param0->unk_08, 3, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_LEVEL, NULL), 3, 0, 1);

    switch (Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_GAME, NULL)) {
    default:
        StringTemplate_SetMetLocationName(param0->unk_08, 4, (SpecialMetLoc_GetId(1, 7)));
        break;
    case VERSION_FIRERED:
    case VERSION_LEAFGREEN:
        StringTemplate_SetMetLocationName(param0->unk_08, 4, (SpecialMetLoc_GetId(1, 3)));
        break;
    case VERSION_HEARTGOLD:
    case VERSION_SOULSILVER:
        StringTemplate_SetMetLocationName(param0->unk_08, 4, (SpecialMetLoc_GetId(1, 4)));
        break;
    case VERSION_RUBY:
    case VERSION_SAPPHIRE:
    case VERSION_EMERALD:
        StringTemplate_SetMetLocationName(param0->unk_08, 4, (SpecialMetLoc_GetId(1, 5)));
        break;
    case VERSION_GAMECUBE:
        StringTemplate_SetMetLocationName(param0->unk_08, 4, (SpecialMetLoc_GetId(1, 8)));
        break;
    case VERSION_DIAMOND:
    case VERSION_PEARL:
        StringTemplate_SetMetLocationName(param0->unk_08, 4, (SpecialMetLoc_GetId(1, 7)));
        break;
    }

    StringTemplate_Format(param0->unk_08, param0->unk_1C.unk_04, v0);
    String_Free(v0);
}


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
