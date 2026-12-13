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

const u16 Unk_020F5578[6][5] = {
    { 0x47, 0x48, 0x49, 0x4A, 0x4B },
    { 0x4C, 0x4D, 0x4E, 0x4F, 0x50 },
    { 0x51, 0x52, 0x53, 0x54, 0x55 },
    { 0x56, 0x57, 0x58, 0x59, 0x5A },
    { 0x5B, 0x5C, 0x5D, 0x5E, 0x5F },
    { 0x60, 0x61, 0x62, 0x63, 0x64 }
};

void InitializeIVsString(PokemonInfoDisplayStruct *param0);

const u16 Unk_020F556C[6] = {
    0x46,
    0x41,
    0x42,
    0x43,
    0x44,
    0x45
};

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
