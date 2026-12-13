/* TVBroadcast_ResetSafariGameData: no Platinum/HGSS twin; drafted by tools/dp/dpjob.py (m2c), matched to the D/P asm by tools/dp/dpmatch.py */
#include "struct_defs/struct_0202E808.h"
#include "struct_defs/tv.h"
#include "unk_0202E2CC.h"

void TVBroadcast_ResetSafariGameData(TVBroadcast *arg0) {
    UnkStruct_0202E808 *temp_r0;

    temp_r0 = TVBroadcast_GetSafariGameData(arg0);
    temp_r0->dummy = 1;
    temp_r0->numPokemonCaught = 0;
}
