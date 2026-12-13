/* HOF_MonGetMetLocationStringId: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (hand), matched to the D/P asm by tools/dp/dpmatch.py */
#include "constants/versions.h"
#include "cutscenes/hall_of_fame_dp.h"
#include "dp_mon_data.h"
#include "generated/pokemon_data_params.h"
#include "pokemon.h"
#include "string_gf.h"
#include "struct_defs/pokemon.h"
#include "trainer_info.h"
#include "dpcall/ReleaseMonLock.h"

u32 PlayerProfile_GetTrainerID(const TrainerInfo *info);

int HOF_MonGetMetLocationStringId(HallOfFameMan *hallOfFameMan, Pokemon *mon, const TrainerInfo *trainerInfo) {
    BOOL reencrypt = Pokemon_EnterDecryptionContext(mon);
    int metStringIndex;

    do {
        int metGame = Pokemon_GetValue(mon, MON_DATA_MET_GAME, NULL);

        if (metGame == VERSION_SAPPHIRE || metGame == VERSION_RUBY || metGame == VERSION_EMERALD) {
            metStringIndex = 4;
            break;
        }
        if (metGame == VERSION_FIRERED || metGame == VERSION_LEAFGREEN) {
            metStringIndex = 3;
            break;
        }
        if (metGame == VERSION_GAMECUBE) {
            metStringIndex = 5;
            break;
        }
        if (Pokemon_GetValue(mon, MON_DATA_FATEFUL_ENCOUNTER, NULL)) {
            metStringIndex = 6;
            break;
        }
        if (PlayerProfile_GetTrainerID(trainerInfo) != Pokemon_GetValue(mon, MON_DATA_OT_ID, NULL)) {
            metStringIndex = 2;
            break;
        }
        TrainerInfo_NameString(trainerInfo, hallOfFameMan->string_1C30);
        Pokemon_GetValue(mon, MON_DATA_OT_NAME_STRING, hallOfFameMan->string_1C4C);
        if (String_Compare(hallOfFameMan->string_1C30, hallOfFameMan->string_1C4C)) {
            metStringIndex = 2;
            break;
        }
        if (Pokemon_GetValue(mon, MON_DATA_MET_LOCATION, NULL) >= 2000) {
            metStringIndex = 6;
        } else if (Pokemon_GetValue(mon, MON_DATA_EGG_MONTH, NULL) == 0) {
            metStringIndex = 0;
        } else {
            metStringIndex = 1;
        }
    } while (0);

    ReleaseMonLock(mon, reencrypt);
    return metStringIndex;
}
