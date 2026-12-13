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

void InitializeIVsString(PokemonInfoDisplayStruct *param0)
{
    int v0[6], v1, v2;
    int v3, v4;

    param0->unk_24.unk_04 = String_Init(((2 * 18) * 2), param0->heapID);

    v0[0] = (Pokemon_GetValue(param0->unk_0C, MON_DATA_HP_IV, NULL));
    v0[1] = (Pokemon_GetValue(param0->unk_0C, MON_DATA_ATK_IV, NULL));
    v0[2] = (Pokemon_GetValue(param0->unk_0C, MON_DATA_DEF_IV, NULL));
    v0[3] = (Pokemon_GetValue(param0->unk_0C, MON_DATA_SPEED_IV, NULL));
    v0[4] = (Pokemon_GetValue(param0->unk_0C, MON_DATA_SPATK_IV, NULL));
    v0[5] = (Pokemon_GetValue(param0->unk_0C, MON_DATA_SPDEF_IV, NULL));

    switch (Pokemon_GetValue(param0->unk_0C, MON_DATA_PERSONALITY, NULL) % 6) {
    default:
    case 0:
        v1 = 0;
        v2 = v0[0];

        if (v2 < v0[1]) {
            v1 = 1;
            v2 = v0[1];
        }

        if (v2 < v0[2]) {
            v1 = 2;
            v2 = v0[2];
        }

        if (v2 < v0[3]) {
            v1 = 3;
            v2 = v0[3];
        }

        if (v2 < v0[4]) {
            v1 = 4;
            v2 = v0[4];
        }

        if (v2 < v0[5]) {
            v1 = 5;
            v2 = v0[5];
        }
        break;
    case 1:
        v1 = 1;
        v2 = v0[1];

        if (v2 < v0[2]) {
            v1 = 2;
            v2 = v0[2];
        }

        if (v2 < v0[3]) {
            v1 = 3;
            v2 = v0[3];
        }

        if (v2 < v0[4]) {
            v1 = 4;
            v2 = v0[4];
        }

        if (v2 < v0[5]) {
            v1 = 5;
            v2 = v0[5];
        }

        if (v2 < v0[0]) {
            v1 = 0;
            v2 = v0[0];
        }
        break;
    case 2:
        v1 = 2;
        v2 = v0[2];

        if (v2 < v0[3]) {
            v1 = 3;
            v2 = v0[3];
        }

        if (v2 < v0[4]) {
            v1 = 4;
            v2 = v0[4];
        }

        if (v2 < v0[5]) {
            v1 = 5;
            v2 = v0[5];
        }

        if (v2 < v0[0]) {
            v1 = 0;
            v2 = v0[0];
        }

        if (v2 < v0[1]) {
            v1 = 1;
            v2 = v0[1];
        }
        break;
    case 3:
        v1 = 3;
        v2 = v0[3];

        if (v2 < v0[4]) {
            v1 = 4;
            v2 = v0[4];
        }

        if (v2 < v0[5]) {
            v1 = 5;
            v2 = v0[5];
        }

        if (v2 < v0[0]) {
            v1 = 0;
            v2 = v0[0];
        }

        if (v2 < v0[1]) {
            v1 = 1;
            v2 = v0[1];
        }

        if (v2 < v0[2]) {
            v1 = 2;
            v2 = v0[2];
        }
        break;
    case 4:
        v1 = 4;
        v2 = v0[4];

        if (v2 < v0[5]) {
            v1 = 5;
            v2 = v0[5];
        }

        if (v2 < v0[0]) {
            v1 = 0;
            v2 = v0[0];
        }

        if (v2 < v0[1]) {
            v1 = 1;
            v2 = v0[1];
        }

        if (v2 < v0[2]) {
            v1 = 2;
            v2 = v0[2];
        }

        if (v2 < v0[3]) {
            v1 = 3;
            v2 = v0[3];
        }
        break;
    case 5:
        v1 = 5;
        v2 = v0[5];

        if (v2 < v0[0]) {
            v1 = 0;
            v2 = v0[0];
        }

        if (v2 < v0[1]) {
            v1 = 1;
            v2 = v0[1];
        }

        if (v2 < v0[2]) {
            v1 = 2;
            v2 = v0[2];
        }

        if (v2 < v0[3]) {
            v1 = 3;
            v2 = v0[3];
        }

        if (v2 < v0[4]) {
            v1 = 4;
            v2 = v0[4];
        }
        break;
    }

    v4 = Unk_020F5578[v1][(v2 % 5)];
    MessageLoader_GetString(param0->unk_04, v4, param0->unk_24.unk_04);
}

extern const u16 Unk_020F556C[6];

void InitializeFlavorAffinityString(PokemonInfoDisplayStruct *param0)
{
    int v0, v1, v2;

    param0->unk_2C.unk_04 = String_Init(((2 * 18) * 2), param0->heapID);
    v1 = 0;

    for (v0 = 0; v0 < 5; v0++) {
        if (Pokemon_GetFlavorAffinity(param0->unk_0C, v0) == 1) {
            v1 = v0 + 1;
        }
    }

    v2 = Unk_020F556C[v1];
    MessageLoader_GetString(param0->unk_04, v2, param0->unk_2C.unk_04);
}

void InitializeFriendshipLevelString(PokemonInfoDisplayStruct *param0)
{
    int v0 = Pokemon_GetValue(param0->unk_0C, MON_DATA_FRIENDSHIP, NULL);
    int v1;

    param0->unk_34.unk_04 = String_Init((((2 * 18) * 2) * 4), param0->heapID);

    if (v0 <= 5) {
        v1 = 105;
    } else if (v0 <= 10) {
        v1 = 106;
    } else if (v0 <= 40) {
        v1 = 107;
    } else {
        v1 = 108;
    }

    MessageLoader_GetString(param0->unk_04, v1, param0->unk_34.unk_04);
}

int DeterminePokemonStatus(Pokemon *param0, BOOL param1, int param2);

void UpdateMonStatusAndTrainerInfo(Pokemon *mon, TrainerInfo *trainerInfo, int sel, int metLocation, enum HeapID heapID);

void UpdateBoxMonStatusAndTrainerInfo(BoxPokemon *boxMon, TrainerInfo *trainerInfo, int sel, int metLocation, enum HeapID heapID);

void AssignTrainerInfoToBoxPokemon(BoxPokemon *boxMon, TrainerInfo *trainerInfo, enum HeapID heapID);

void BoxPokemon_SetMetLocationAndDate(BoxPokemon *boxMon, int metLocation, int isHatch);

void BoxPokemon_ResetMetLocationAndDate(BoxPokemon *boxMon, int isHatch);

void BoxPokemon_SetMetLevelToCurrentLevel(BoxPokemon *boxMon);

void BoxPokemon_SetFatefulEncounterFlag(BoxPokemon *boxMon);
