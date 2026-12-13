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

void sub_0209282C(PokemonInfoDisplayStruct *param0)
{
    if (param0->unk_14.unk_04 != NULL) {
        Heap_Free(param0->unk_14.unk_04);
    }

    if (param0->unk_1C.unk_04 != NULL) {
        Heap_Free(param0->unk_1C.unk_04);
    }

    if (param0->unk_24.unk_04 != NULL) {
        Heap_Free(param0->unk_24.unk_04);
    }

    if (param0->unk_2C.unk_04 != NULL) {
        Heap_Free(param0->unk_2C.unk_04);
    }

    if (param0->unk_34.unk_04 != NULL) {
        Heap_Free(param0->unk_34.unk_04);
    }

    StringTemplate_Free(param0->unk_08);
    MessageLoader_Free(param0->unk_04);
    Heap_Free(param0);
}

void InitializeNatureRelatedString(PokemonInfoDisplayStruct *param0)
{
    int v0 = Pokemon_GetNature(param0->unk_0C);

    if (v0 > 24) {
        return;
    }

    param0->unk_14.unk_04 = String_Init(((2 * 18) * 2), param0->heapID);
    MessageLoader_GetString(param0->unk_04, (24 + v0), param0->unk_14.unk_04);
}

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
