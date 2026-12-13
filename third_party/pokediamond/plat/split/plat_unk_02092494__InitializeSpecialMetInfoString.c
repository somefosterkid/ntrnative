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
void InitializeSpecialMetInfoString(PokemonInfoDisplayStruct *param0, int param1, int param2);

void InitializeSpecialMetInfoString(PokemonInfoDisplayStruct *param0, int param1, int param2)
{
    String *v0 = String_Init((((2 * 18) * 2) * 5), param0->heapID);

    param0->unk_1C.unk_04 = String_Init((((2 * 18) * 2) * 5), param0->heapID);

    MessageLoader_GetString(param0->unk_04, param1, v0);

    if (param2 == 0) {
        StringTemplate_SetNumber(param0->unk_08, 5, Pokemon_GetValue(param0->unk_0C, MON_DATA_EGG_YEAR, NULL), 2, 2, 1);
        StringTemplate_SetMonthName(param0->unk_08, 6, Pokemon_GetValue(param0->unk_0C, MON_DATA_EGG_MONTH, NULL));
        StringTemplate_SetNumber(param0->unk_08, 7, Pokemon_GetValue(param0->unk_0C, MON_DATA_EGG_DAY, NULL), 2, 0, 1);
        StringTemplate_SetMetLocationName(param0->unk_08, 8, Pokemon_GetValue(param0->unk_0C, MON_DATA_EGG_LOCATION, NULL));
    } else {
        StringTemplate_SetNumber(param0->unk_08, 5, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_YEAR, NULL), 2, 2, 1);
        StringTemplate_SetMonthName(param0->unk_08, 6, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_MONTH, NULL));
        StringTemplate_SetNumber(param0->unk_08, 7, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_DAY, NULL), 2, 0, 1);
        StringTemplate_SetMetLocationName(param0->unk_08, 8, Pokemon_GetValue(param0->unk_0C, MON_DATA_MET_LOCATION, NULL));
    }

    StringTemplate_Format(param0->unk_08, param0->unk_1C.unk_04, v0);
    String_Free(v0);
}
