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
static void InitializeAlternateMetInfoString(PokemonInfoDisplayStruct *param0, int param1);
static void InitializeSpecialMetInfoString(PokemonInfoDisplayStruct *param0, int param1, int param2);
static void InitializeIVsString(PokemonInfoDisplayStruct *param0);
static void InitializeFlavorAffinityString(PokemonInfoDisplayStruct *param0);
static void InitializeFriendshipLevelString(PokemonInfoDisplayStruct *param0);
void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *param1, enum HeapID heapID);
void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch);
void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);
void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);
static void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);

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

void UpdateBoxMonStatusAndTrainerInfo(BoxPokemon *boxMon, TrainerInfo *trainerInfo, int sel, int metLocation, enum HeapID heapID);

void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *trainerInfo, enum HeapID heapID)
{
    int v0 = TrainerInfo_ID(trainerInfo);
    int v1 = TrainerInfo_Gender(trainerInfo);
    String *v2 = TrainerInfo_NameNewString(trainerInfo, heapID);

    BoxPokemon_SetValue(boxMon, MON_DATA_OT_ID, &v0);
    BoxPokemon_SetValue(boxMon, 0x9c, &v1);
    BoxPokemon_SetValue(boxMon, 0x90, v2);
    String_Free(v2);
}

void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch)
{
    RTCDate date;

    GetCurrentDate(&date);

    if (isHatch == FALSE) {
        BoxPokemon_SetValue(boxMon, 0x97, &metLocation);
        BoxPokemon_SetValue(boxMon, 0x91, &date.year);
        BoxPokemon_SetValue(boxMon, 0x92, &date.month);
        BoxPokemon_SetValue(boxMon, 0x93, &date.day);
    } else {
        BoxPokemon_SetValue(boxMon, 0x98, &metLocation);
        BoxPokemon_SetValue(boxMon, 0x94, &date.year);
        BoxPokemon_SetValue(boxMon, 0x95, &date.month);
        BoxPokemon_SetValue(boxMon, 0x96, &date.day);
    }
}

void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);

void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);

void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);
